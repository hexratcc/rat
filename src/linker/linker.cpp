#include "linker_internal.h"

#include "elf_file.h"

namespace rat {
	using namespace elf;

	namespace detail {
		constexpr const C8* kInterp = "/lib64/ld-linux-x86-64.so.2";

		B32 isGotReloc(U32 t) {
			B32 gotpcrel = t == R_X86_64_GOTPCREL || t == R_X86_64_GOTPCRELX;
			return gotpcrel || t == R_X86_64_REX_GOTPCRELX || t == R_X86_64_GOTTPOFF;
		}
	} // namespace detail

	B32 Linker::loadInputs() {
		Set<String> seenInputs;
		for(const String& p : opt.inputs) {
			// collapse repeated paths
			if(!seenInputs.insert(p).second) continue;
			List<U8> img;
			if(!readWhole(p, img)) {
				err = "cannot read '" + p + "'";
				return false;
			}
			if(img.size() >= 8 && memcmp(img.data(), "!<arch>\n", 8) == 0) {
				archives.push_back(parseArchive(p, std::move(img)));
				continue;
			}
			// positional shared object is a lib
			if(img.size() >= 18 && hasElfMagic(img.data()) && le::rd16(&img[16]) == ET_DYN) {
				libFiles.push_back(p);
				continue;
			}
			InObject obj;
			if(!loadObject(std::move(img), p, obj, seenGroups, err)) return false;
			objs.push_back(std::move(obj));
		}
		return true;
	}

	B32 Linker::pullArchives() {
		// lazily pull members satisfying undefined syms
		if(archives.empty()) return true;
		B32 changed = true;
		while(changed) {
			changed = false;
			// names defined so far
			Set<std::string_view> def;
			for(const InObject& obj : objs)
				for(const InSym& s : obj.syms)
					if(!s.undef && s.bind != STB_LOCAL && !s.abs) def.insert(s.name);
			// referenced but not yet defined
			Set<std::string_view> undef;
			for(const InObject& obj : objs)
				for(const InRel& r : obj.rels) {
					const InSym& s = obj.syms[r.sym];
					if(obj.sections[r.secIdx].bucket == BDebug) continue; // debug refs never pull
					if(s.undef && !s.name.empty() && !def.count(s.name)) undef.insert(s.name);
				}
			for(ArchiveFile& ar : archives) {
				for(std::string_view nm : undef) {
					auto it = ar.index.find(String(nm));
					if(it == ar.index.end() || ar.pulled.count(it->second)) continue;
					U64 memOff = it->second;
					U64 dataOff = memOff + 60;
					U64 sz = arMemberSize(ar.data, memOff);
					if(dataOff + sz > ar.data.size()) continue;
					List<U8> img(ar.data.begin() + dataOff, ar.data.begin() + dataOff + sz);
					InObject obj;
					String memPath = ar.path + "(" + std::to_string(memOff) + ")";
					if(!loadObject(std::move(img), memPath, obj, seenGroups, err)) return false;
					objs.push_back(std::move(obj));
					ar.pulled.insert(memOff);
					changed = true;
				}
			}
		}
		return true;
	}

	B32 Linker::loadLibraries() {
		List<String> want = opt.libs;
		if(want.empty()) want = {"c", "m"};
		// _start calls __libc_start_main, so libc is always needed
		if(std::find(want.begin(), want.end(), "c") == want.end()) want.push_back("c");
		List<String> paths = opt.libPaths;
		// host lib dirs (nix/non-fhs) then fhs fallbacks
		paths.insert(paths.end(), hostLibDirs().begin(), hostLibDirs().end());
		paths.push_back("/lib/x86_64-linux-gnu");
		paths.push_back("/usr/lib/x86_64-linux-gnu");
		paths.push_back("/lib64");
		paths.push_back("/usr/lib64");
		paths.push_back("/usr/lib");
		paths.push_back("/lib");
		for(const String& l : want) {
			String path;
			if(!findLibrary(l, paths, path)) {
				err = "cannot find library -l" + l;
				return false;
			}
			libFiles.push_back(std::move(path));
		}
		return loadLibcNonshared(paths);
	}

	// glibc keeps atexit in libc_nonshared.a, a shared library before libc may define it first
	B32 Linker::loadLibcNonshared(const List<String>& paths) {
		String path;
		List<U8> img;
		for(const String& dir : paths) {
			path = dir + "/libc_nonshared.a";
			if(readWhole(path, img)) break;
		}
		if(img.empty()) return true;
		ArchiveFile& archive = archives.emplace_back(parseArchive(path, std::move(img)));
		detail::NeedTable table;
		for(const auto& [name, offset] : archive.index) table.note(name, false);
		U32 foundRequired = 0;
		for(const String& libPath : libFiles) {
			Lib lib;
			if(!loadLibrary(libPath, lib, err)) return false;
			if(lib.soname == "libc.so.6") break;
			table.matchLibrary(lib, foundRequired);
		}
		for(const detail::Need& need : table.needs)
			if(need.found) archive.index.erase(String(need.name));
		return true;
	}

	void Linker::collectGlobals() {
		// pick defining object per global
		for(U32 oi = 0; oi < objs.size(); ++oi) {
			const InObject& obj = objs[oi];
			for(U32 si = 0; si < obj.syms.size(); ++si) {
				const InSym& s = obj.syms[si];
				if(s.undef || s.bind == STB_LOCAL || s.abs) continue;
				auto [it, fresh] = globals.try_emplace(s.name);
				Def& d = it->second;
				B32 realDef = !fresh && !d.common;
				if(s.common) {
					if(realDef) continue; // real def beats tentative
					d.common = true;
					d.comSize = std::max(d.comSize, s.size);
					d.comAlign = std::max(d.comAlign, s.value);
					continue;
				}
				// only a strong replaces an existing weak
				if(realDef && (s.bind == STB_WEAK || objs[d.obj].syms[d.sym].bind != STB_WEAK)) continue;
				d.common = false;
				d.obj = oi;
				d.sym = si;
			}
		}
	}

	void detail::NeedTable::note(std::string_view name, B32 required) {
		auto it = index.find(name);
		if(it == index.end()) {
			std::string_view stable(names.internString(name.data(), name.size()), name.size());
			it = index.emplace(stable, (U32)needs.size()).first;
			needs.push_back({stable});
		}
		needs[it->second].required |= required;
	}

	// marks the needs lib defines, true when it defines any
	B32 detail::NeedTable::matchLibrary(const Lib& lib, U32& foundRequired) {
		B32 used = false;
		U32 n = (U32)(lib.dynsym.size() / 24);
		const C8* strs = (const C8*)lib.dynstr.data();
		for(U32 i = 0; i < n; ++i) {
			const U8* p = lib.dynsym.data() + (U64)i * 24;
			if(le::rd16(p + 6) == SHN_UNDEF) continue;
			U8 bind = (U8)(p[4] >> 4);
			if(bind != STB_GLOBAL && bind != STB_WEAK && bind != STB_GNU_UNIQUE) continue;
			U32 nameOff = le::rd32(p);
			if(nameOff >= lib.dynstr.size() || !strs[nameOff]) continue;
			auto it = index.find(strs + nameOff);
			if(it == index.end() || needs[it->second].found) continue;
			Need& nd = needs[it->second];
			nd.found = true;
			nd.type = (U8)(p[4] & 0xf);
			nd.size = le::rd64(p + 16);
			used = true;
			if(nd.required) foundRequired++;
		}
		return used;
	}

	// loads libs until every required undefined name is found, records the used ones
	B32 Linker::resolveExternals() {
		detail::NeedTable table;
		table.note("__libc_start_main", true);
		for(const InObject& obj : objs) {
			for(const InRel& r : obj.rels) {
				const InSym& s = obj.syms[r.sym];
				if(obj.sections[r.secIdx].bucket == BDebug) continue; // unresolved debug refs read as 0
				B32 resolvedHere = !s.undef || globals.count(s.name) || detail::isLinkerSym(s.name);
				if(!resolvedHere && !s.name.empty()) table.note(s.name, s.bind != STB_WEAK);
			}
		}
		U32 totalRequired = 0;
		for(const detail::Need& nd : table.needs)
			if(nd.required) ++totalRequired;
		U32 foundRequired = 0;
		for(const String& path : libFiles) {
			if(foundRequired == totalRequired) break;
			Lib lib;
			if(!loadLibrary(path, lib, err)) return false;
			if(table.matchLibrary(lib, foundRequired)) neededLibs.push_back(lib.soname);
		}
		return importNeeds(table);
	}

	B32 Linker::importNeeds(const detail::NeedTable& table) {
		for(const detail::Need& nd : table.needs) {
			String name(nd.name);
			if(!nd.found) {
				if(name == "__libc_start_main") {
					err = "libc is missing __libc_start_main";
					return false;
				}
				if(nd.required) {
					err = "undefined symbol '" + name + "'";
					return false;
				}
				continue;
			}
			B32 isData = nd.type == STT_OBJECT;
			Import::Kind kind = isData ? Import::Data : Import::Func;
			U64 copySize = isData ? nd.size : 0; // the .bss COPY slot
			importIndex.emplace(name, (U32)imports.size());
			imports.push_back({kind, 0, 0, copySize});
			importNames.push_back(name);
		}
		return true;
	}

	// "L:obj:sym" for a local def, "G:name" otherwise
	String Linker::gotKey(U32 oi, const InRel& r) const {
		const InSym& s = objs[oi].syms[r.sym];
		if(!s.undef && s.bind == STB_LOCAL)
			return "L:" + std::to_string(oi) + ":" + std::to_string(r.sym);
		return "G:" + s.name;
	}

	// got slot per gotpcrel-family ref
	void Linker::assignGot() {
		for(U32 oi = 0; oi < objs.size(); ++oi) {
			const InObject& obj = objs[oi];
			for(const InRel& r : obj.rels) {
				if(!detail::isGotReloc(r.type)) continue;
				String key = gotKey(oi, r);
				if(gotIndex.count(key)) continue;
				const InSym& s = obj.syms[r.sym];
				GotSlot g;
				// a local or resolved global holds its own address, an import needs GLOB_DAT
				if(key[0] == 'G' && !globals.count(s.name)) {
					auto im = importIndex.find(s.name);
					if(im != importIndex.end()) {
						g.isImport = true;
						g.dynIndex = im->second; // patched in write()
					}
				}
				gotIndex.emplace(key, (U32)gotSlots.size());
				gotSlots.push_back(g);
			}
		}
	}

	B32 Linker::run() {
		interp = opt.interp;
		if(interp.empty()) interp = hostLoader();
		if(interp.empty()) interp = detail::kInterp;
		rpaths = opt.rpaths;
		if(rpaths.empty()) rpaths = hostLibDirs();
		if(!loadInputs() || !loadLibraries() || !pullArchives()) return false;
		collectGlobals();
		if(!resolveExternals()) return false;
		assignGot();
		layout();
		if(!applyRelocs()) return false;
		if(size[OEhFrameHdr]) buildEhFrameHdr();
		return write();
	}

	B32 link(const LinkOptions& opt, String& err) {
		Linker linker(opt);
		if(linker.run()) return true;
		err = linker.err;
		return false;
	}
} // namespace rat
