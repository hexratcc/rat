#include "target/dwarf.h"

#include "byte_io.h"
#include "ir/module.h"

namespace rat {
	namespace detail {
		// clang-format off
		constexpr U32 DW_TAG_array_type             = 0x01;
		constexpr U32 DW_TAG_enumeration_type       = 0x04;
		constexpr U32 DW_TAG_formal_parameter       = 0x05;
		constexpr U32 DW_TAG_lexical_block          = 0x0b;
		constexpr U32 DW_TAG_member                 = 0x0d;
		constexpr U32 DW_TAG_pointer_type           = 0x0f;
		constexpr U32 DW_TAG_compile_unit           = 0x11;
		constexpr U32 DW_TAG_structure_type         = 0x13;
		constexpr U32 DW_TAG_subroutine_type        = 0x15;
		constexpr U32 DW_TAG_typedef                = 0x16;
		constexpr U32 DW_TAG_union_type             = 0x17;
		constexpr U32 DW_TAG_unspecified_parameters = 0x18;
		constexpr U32 DW_TAG_inlined_subroutine     = 0x1d;
		constexpr U32 DW_TAG_subrange_type          = 0x21;
		constexpr U32 DW_TAG_base_type              = 0x24;
		constexpr U32 DW_TAG_const_type             = 0x26;
		constexpr U32 DW_TAG_enumerator             = 0x28;
		constexpr U32 DW_TAG_subprogram             = 0x2e;
		constexpr U32 DW_TAG_variable               = 0x34;
		constexpr U32 DW_TAG_volatile_type          = 0x35;

		constexpr B32 DW_CHILDREN_yes = true;

		constexpr U32 DW_AT_location             = 0x02;
		constexpr U32 DW_AT_name                 = 0x03;
		constexpr U32 DW_AT_byte_size            = 0x0b;
		constexpr U32 DW_AT_bit_size             = 0x0d;
		constexpr U32 DW_AT_stmt_list            = 0x10;
		constexpr U32 DW_AT_low_pc               = 0x11;
		constexpr U32 DW_AT_high_pc              = 0x12;
		constexpr U32 DW_AT_language             = 0x13;
		constexpr U32 DW_AT_comp_dir             = 0x1b;
		constexpr U32 DW_AT_const_value          = 0x1c;
		constexpr U32 DW_AT_inline               = 0x20;
		constexpr U32 DW_AT_producer             = 0x25;
		constexpr U32 DW_AT_prototyped           = 0x27;
		constexpr U32 DW_AT_abstract_origin      = 0x31;
		constexpr U32 DW_AT_count                = 0x37;
		constexpr U32 DW_AT_data_member_location = 0x38;
		constexpr U32 DW_AT_decl_column          = 0x39;
		constexpr U32 DW_AT_decl_file            = 0x3a;
		constexpr U32 DW_AT_decl_line            = 0x3b;
		constexpr U32 DW_AT_declaration          = 0x3c;
		constexpr U32 DW_AT_encoding             = 0x3e;
		constexpr U32 DW_AT_external             = 0x3f;
		constexpr U32 DW_AT_frame_base           = 0x40;
		constexpr U32 DW_AT_type                 = 0x49;
		constexpr U32 DW_AT_ranges               = 0x55;
		constexpr U32 DW_AT_call_column          = 0x57;
		constexpr U32 DW_AT_call_file            = 0x58;
		constexpr U32 DW_AT_call_line            = 0x59;
		constexpr U32 DW_AT_data_bit_offset      = 0x6b;

		constexpr U32 DW_FORM_addr         = 0x01;
		constexpr U32 DW_FORM_string       = 0x08;
		constexpr U32 DW_FORM_sdata        = 0x0d;
		constexpr U32 DW_FORM_udata        = 0x0f;
		constexpr U32 DW_FORM_ref4         = 0x13;
		constexpr U32 DW_FORM_sec_offset   = 0x17;
		constexpr U32 DW_FORM_exprloc      = 0x18;
		constexpr U32 DW_FORM_flag_present = 0x19;

		constexpr U8 DW_OP_addr           = 0x03;
		constexpr U8 DW_OP_deref          = 0x06;
		constexpr U8 DW_OP_consts         = 0x11;
		constexpr U8 DW_OP_regx           = 0x90;
		constexpr U8 DW_OP_fbreg          = 0x91;
		constexpr U8 DW_OP_bregx          = 0x92;
		constexpr U8 DW_OP_call_frame_cfa = 0x9c;
		constexpr U8 DW_OP_stack_value    = 0x9f;

		constexpr U8 DW_LE_end_of_list = 0;
		constexpr U8 DW_LE_offset_pair = 4; // same in rnglists and loclists

		constexpr U8 DW_LNS_copy         = 1;
		constexpr U8 DW_LNS_advance_pc   = 2;
		constexpr U8 DW_LNS_advance_line = 3;
		constexpr U8 DW_LNS_set_file     = 4;
		constexpr U8 DW_LNS_set_column   = 5;

		constexpr U8 DW_LNE_end_sequence = 1;
		constexpr U8 DW_LNE_set_address  = 2;

		constexpr U8 DW_LNCT_path            = 1;
		constexpr U8 DW_LNCT_directory_index = 2;

		constexpr U8 DW_CFA_advance_loc  = 0x40;
		constexpr U8 DW_CFA_offset       = 0x80;
		constexpr U8 DW_CFA_advance_loc4 = 0x04;
		constexpr U8 DW_CFA_def_cfa      = 0x0c;

		constexpr U8 DW_EH_PE_pcrel_sdata4 = 0x1b;
		constexpr U8 DW_LANG_C99           = 0x0c;
		constexpr U8 DW_UT_compile         = 1;
		constexpr U8 DW_INL_inlined        = 1;

		constexpr U8 DW_ATE_boolean       = 0x02;
		constexpr U8 DW_ATE_complex_float = 0x03;
		constexpr U8 DW_ATE_float         = 0x04;
		constexpr U8 DW_ATE_signed        = 0x05;
		constexpr U8 DW_ATE_signed_char   = 0x06;
		constexpr U8 DW_ATE_unsigned      = 0x07;
		constexpr U8 DW_ATE_unsigned_char = 0x08;
		// clang-format on

		// clang-format off
		// x86-64, rsp and the return address column
		constexpr U32 kDwarfSp = 7;
		constexpr U32 kDwarfRa = 16;

		constexpr U8 kLineHeader[] = {
			1,    // min_inst_length
			1,    // max_ops
			1,    // default_is_stmt
			0xfb, // line_base, -5
			14,   // line_range
			13,   // opcode_base
			0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, // standard opcode lengths
		};

		constexpr U8 kDirectoryFormat[] = {
			1, // format count
			DW_LNCT_path, DW_FORM_string,
			1, // directory count
		};

		constexpr U8 kFileFormat[] = {
			2, // format count
			DW_LNCT_path,            DW_FORM_string,
			DW_LNCT_directory_index, DW_FORM_udata,
		};

		constexpr U8 kCieHeader[] = {
			1,           // version
			'z', 'R', 0, // augmentation
			1,           // code alignment
			0x78,        // data alignment, -8 as sleb
			kDwarfRa,    // return address column
			1,           // augmentation data length
			DW_EH_PE_pcrel_sdata4,
		};
		// clang-format on

		U8 baseEncoding(DebugType::Kind kind) {
			using Kind = DebugType::Kind;
			switch(kind) {
			case Kind::Signed: return DW_ATE_signed;
			case Kind::Unsigned: return DW_ATE_unsigned;
			case Kind::SignedChar: return DW_ATE_signed_char;
			case Kind::UnsignedChar: return DW_ATE_unsigned_char;
			case Kind::Bool: return DW_ATE_boolean;
			case Kind::Float: return DW_ATE_float;
			case Kind::ComplexFloat: return DW_ATE_complex_float;
			default: break;
			}
			assert(false && "not a base type");
			return 0;
		}

		U32 typeTag(DebugType::Kind kind) {
			using Kind = DebugType::Kind;
			switch(kind) {
			case Kind::Pointer: return DW_TAG_pointer_type;
			case Kind::Struct: return DW_TAG_structure_type;
			case Kind::Union: return DW_TAG_union_type;
			case Kind::Array: return DW_TAG_array_type;
			case Kind::Function: return DW_TAG_subroutine_type;
			case Kind::Typedef: return DW_TAG_typedef;
			case Kind::Enum: return DW_TAG_enumeration_type;
			case Kind::Const: return DW_TAG_const_type;
			case Kind::Volatile: return DW_TAG_volatile_type;
			default: return DW_TAG_base_type;
			}
		}

		B32 hasByteSize(U32 tag) {
			switch(tag) {
			case DW_TAG_base_type:
			case DW_TAG_pointer_type:
			case DW_TAG_structure_type:
			case DW_TAG_union_type:
			case DW_TAG_enumeration_type: return true;
			default: return false;
			}
		}

		void DieWriter::openDie() {
			dieAt = (U32)info.size();
			info.push_back(0);
			decl.assign(2, 0);
		}

		void DieWriter::attr(U32 name, U32 form) {
			if(decl.empty()) openDie();
			decl.push_back((C8)name);
			decl.push_back((C8)form);
		}

		void DieWriter::string(U32 name, const String& s) {
			attr(name, DW_FORM_string);
			le::putString(info, s);
		}

		void DieWriter::udata(U32 name, U64 v) {
			attr(name, DW_FORM_udata);
			le::uleb(info, v);
		}

		void DieWriter::reloc(U32 name, U32 form, U32 symIndex, I64 addend) {
			attr(name, form);
			if(form == DW_FORM_exprloc) // the address of a static
				info.insert(info.end(), {1 + kPtrBytes, DW_OP_addr});
			RelocKind kind = RelocKind::Abs64;
			U32 bytes = 8;
			if(form == DW_FORM_sec_offset) {
				kind = RelocKind::Abs32;
				bytes = 4;
			}
			obj.addReloc(ObjectFile::DebugInfo, (U32)info.size(), symIndex, kind, addend);
			info.insert(info.end(), bytes, 0);
		}

		void DieWriter::ref(U32 name, const void* target) {
			attr(name, DW_FORM_ref4);
			refs.push_back({(U32)info.size(), target});
			le::put32(info, 0);
		}

		void DieWriter::type(U32 name, const DebugType* t) {
			ref(name, t);
			B32 fresh = dieOff.try_emplace(t, 0).second;
			if(fresh) pendingTypes.push_back(t);
		}

		void DieWriter::declLoc(SrcLoc loc) {
			udata(DW_AT_decl_file, loc.file);
			udata(DW_AT_decl_line, loc.line);
			if(loc.col) udata(DW_AT_decl_column, loc.col);
		}

		void DieWriter::callLoc(SrcLoc loc) {
			udata(DW_AT_call_file, loc.file);
			udata(DW_AT_call_line, loc.line);
			if(loc.col) udata(DW_AT_call_column, loc.col);
		}

		U32 varTag(const DebugVar& v) {
			if(v.isParam) return DW_TAG_formal_parameter;
			return DW_TAG_variable;
		}

		void DieWriter::describeVar(const DebugVar& v) {
			string(DW_AT_name, v.name);
			declLoc(v.decl);
			type(DW_AT_type, v.type);
		}

		void DieWriter::describeFunc(const DebugFunc& f) {
			string(DW_AT_name, f.name);
			declLoc(f.decl);
			attr(DW_AT_prototyped, DW_FORM_flag_present);
			if(f.ret) type(DW_AT_type, f.ret);
			if(f.external) attr(DW_AT_external, DW_FORM_flag_present);
		}

		// The expression is always shorter than 128 bytes, so its length takes one byte
		void locExpr(List<U8>& out, const VarLoc& loc, B32 indirect) {
			U32 at = (U32)out.size();
			out.push_back(0);
			if(loc.kind == VarLoc::Kind::Const) { // a constant address names memory
				out.push_back(DW_OP_consts);
				le::sleb(out, loc.value);
				if(!indirect) out.push_back(DW_OP_stack_value);
			} else if(loc.kind == VarLoc::Kind::Frame) {
				out.push_back(DW_OP_fbreg);
				le::sleb(out, loc.value);
				if(indirect) out.push_back(DW_OP_deref);
			} else if(indirect) { // a register holding the address names the memory it points at
				out.insert(out.end(), {DW_OP_bregx, (U8)loc.reg, 0});
			} else {
				out.insert(out.end(), {DW_OP_regx, (U8)loc.reg});
			}
			out[at] = (U8)(out.size() - at - 1);
		}

		// offsets are from the unit base, .text
		void offsetPair(List<U8>& out, U32 textOff, U32 start, U32 end) {
			out.push_back(DW_LE_offset_pair);
			le::uleb(out, textOff + start);
			le::uleb(out, textOff + end);
		}

		U32 DieWriter::emit(U32 tag, B32 children) {
			if(decl.empty()) openDie();
			decl[0] = (C8)tag;
			decl[1] = (C8)children;
			auto [it, fresh] = abbrevCode.try_emplace(decl, (U32)abbrevCode.size() + 1);
			if(fresh) {
				assert(it->second < 0x80 && "openDie leaves one byte for the code");
				abbrev.push_back((U8)it->second);
				abbrev.insert(abbrev.end(), decl.begin(), decl.end());
				abbrev.insert(abbrev.end(), {0, 0});
			}
			info[dieAt] = (U8)it->second;
			decl.clear();
			return dieAt;
		}

		// one range as low and high pc, several as a .debug_rnglists list.
		// list offsets are from the unit base, .text
		void DieWriter::pcRanges(const List<PcRange>& r, U32 textOff) {
			if(r.size() == 1) {
				U32 textSym = obj.sectionSymbol(ObjectFile::Text);
				reloc(DW_AT_low_pc, DW_FORM_addr, textSym, textOff + r[0].start);
				udata(DW_AT_high_pc, r[0].end - r[0].start);
				return;
			}
			U32 listSym = obj.sectionSymbol(ObjectFile::DebugRnglists);
			reloc(DW_AT_ranges, DW_FORM_sec_offset, listSym, (I64)rnglists.size());
			for(const PcRange& p : r) offsetPair(rnglists, textOff, p.start, p.end);
			rnglists.push_back(DW_LE_end_of_list);
		}

		void DieWriter::typeDie(const DebugType* t) {
			using Kind = DebugType::Kind;
			Kind k = t->kind;
			U32 tag = typeTag(k);
			if(!t->name.empty()) string(DW_AT_name, t->name);
			if(tag == DW_TAG_base_type) udata(DW_AT_encoding, baseEncoding(k));
			if(t->incomplete)
				attr(DW_AT_declaration, DW_FORM_flag_present);
			else if(hasByteSize(tag))
				udata(DW_AT_byte_size, t->size);
			if(k == Kind::Function) attr(DW_AT_prototyped, DW_FORM_flag_present);
			if(k == Kind::Typedef || k == Kind::Enum) declLoc(t->decl);
			if(t->elem) type(DW_AT_type, t->elem);
			B32 hasLists = !t->members.empty() || !t->params.empty() || !t->enumerators.empty();
			B32 children = hasLists || k == Kind::Array || t->variadic;
			dieOff[t] = emit(tag, children);
			if(!children) return;
			typeChildren(*t);
			endChildren(t->variadic);
		}

		void DieWriter::typeChildren(const DebugType& t) {
			for(const DebugType::Member& m : t.members) {
				if(!m.name.empty()) string(DW_AT_name, m.name);
				type(DW_AT_type, m.type);
				if(m.bitSize) {
					udata(DW_AT_data_bit_offset, (U64)m.offset * 8 + m.bitOffset);
					udata(DW_AT_bit_size, m.bitSize);
				} else {
					udata(DW_AT_data_member_location, m.offset);
				}
				emit(DW_TAG_member);
			}
			if(t.kind == DebugType::Kind::Array) {
				if(t.count) udata(DW_AT_count, t.count);
				emit(DW_TAG_subrange_type);
			}
			for(const DebugType* p : t.params) {
				type(DW_AT_type, p);
				emit(DW_TAG_formal_parameter);
			}
			for(const auto& [name, value] : t.enumerators) {
				string(DW_AT_name, name);
				attr(DW_AT_const_value, DW_FORM_sdata);
				le::sleb(info, value);
				emit(DW_TAG_enumerator);
			}
		}

		// ends the children of a function or type
		void DieWriter::endChildren(B32 variadic) {
			if(variadic) emit(DW_TAG_unspecified_parameters);
			info.push_back(0);
		}

		// a static whose storage was never emitted gets no die
		B32 DieWriter::hasStorage(const DebugVar& v) {
			return v.symbol.empty() || mod.getGlobal(v.symbol);
		}

		void DieWriter::globalDie(const DebugVar& v) {
			const Global* g = mod.getGlobal(v.symbol);
			if(!g) return;
			describeVar(v);
			if(!g->isInternal()) attr(DW_AT_external, DW_FORM_flag_present);
			reloc(DW_AT_location, DW_FORM_exprloc, obj.symbolIndex(v.symbol), 0);
			emit(DW_TAG_variable);
		}

		// a variable copy, named by its abstract die when it sits in inlined code.
		// without a location gdb reports it as optimized out
		void DieWriter::instDie(const ScopeTree& tree, U32 inst) {
			const DebugVarInst& vi = tree.body.vars[inst];
			const DebugVar& v = *vi.var;
			if(!hasStorage(v)) return;
			if(tree.inInlined[vi.scope])
				ref(DW_AT_abstract_origin, &v);
			else
				describeVar(v);
			I32 frameOff = tree.func.varFrameOff[inst];
			const List<VarRange>& r = tree.func.varRanges[inst];
			if(!v.symbol.empty()) {
				reloc(DW_AT_location, DW_FORM_exprloc, obj.symbolIndex(v.symbol), 0);
			} else if(frameOff != kNoFrameSlot) {
				VarLoc frameSlot{VarLoc::Kind::Frame, 0, frameOff};
				attr(DW_AT_location, DW_FORM_exprloc);
				locExpr(info, frameSlot, false);
			} else if(!r.empty()) {
				U32 listSym = obj.sectionSymbol(ObjectFile::DebugLoclists);
				reloc(DW_AT_location, DW_FORM_sec_offset, listSym, (I64)loclists.size());
				for(const VarRange& range : r) {
					offsetPair(loclists, tree.func.textOff, range.start, range.end);
					locExpr(loclists, range.loc, vi.indirect);
				}
				loclists.push_back(DW_LE_end_of_list);
			}
			emit(varTag(v));
		}

		void DieWriter::scopeDie(const ScopeTree& tree, U32 scope) {
			const DebugScope& s = tree.body.scopes[scope];
			U32 tag = DW_TAG_lexical_block;
			if(s.inlined) {
				tag = DW_TAG_inlined_subroutine;
				ref(DW_AT_abstract_origin, s.inlined);
			}
			pcRanges(tree.func.scopes[scope], tree.func.textOff);
			if(s.inlined) callLoc(tree.body.locs[s.callLoc].src);
			B32 children = hasDies(tree, scope);
			emit(tag, children);
			scopeChildren(tree, scope);
			if(children) endChildren(false);
		}

		// a lexical block without code emits its vars and children in the parent, an inlined call
		// without code emits nothing
		void DieWriter::scopeChildren(const ScopeTree& tree, U32 scope) {
			for(U32 inst : tree.vars[scope]) instDie(tree, inst);
			for(U32 kid : tree.kids[scope]) {
				B32 hasCode = !tree.func.scopes[kid].empty();
				if(tree.body.scopes[kid].inlined) {
					if(hasCode) scopeDie(tree, kid);
				} else if(hasCode && hasDies(tree, kid)) {
					scopeDie(tree, kid);
				} else {
					scopeChildren(tree, kid);
				}
			}
		}

		// whether scopeChildren emits anything
		B32 DieWriter::hasDies(const ScopeTree& tree, U32 scope) {
			for(U32 inst : tree.vars[scope])
				if(hasStorage(*tree.body.vars[inst].var)) return true;
			for(U32 kid : tree.kids[scope]) {
				if(tree.body.scopes[kid].inlined) {
					if(!tree.func.scopes[kid].empty()) return true;
				} else if(hasDies(tree, kid)) {
					return true;
				}
			}
			return false;
		}

		ScopeTree DieWriter::indexScopes(const EncodedFunc& func) {
			const DebugBody& body = *func.fn->getDebug();
			U32 n = (U32)body.scopes.size();
			ScopeTree tree{func, body, List<List<U32>>(n), List<List<U32>>(n), List<U8>(n)};
			for(U32 s = 1; s < n; ++s) {
				const DebugScope& sc = body.scopes[s];
				tree.kids[sc.parent].push_back(s);
				tree.inInlined[s] = sc.inlined || tree.inInlined[sc.parent]; // parents come first
				if(!sc.inlined) continue;
				B32 fresh = dieOff.try_emplace(sc.inlined, 0).second;
				if(fresh) pendingFuncs.push_back(sc.inlined);
			}
			for(U32 i = 0; i < body.vars.size(); ++i) tree.vars[body.vars[i].scope].push_back(i);
			return tree;
		}

		void DieWriter::funcDie(const EncodedFunc& func) {
			ScopeTree tree = indexScopes(func);
			describeFunc(*tree.body.func);
			pcRanges({{0, func.size}}, func.textOff);
			attr(DW_AT_frame_base, DW_FORM_exprloc);
			info.insert(info.end(), {1, DW_OP_call_frame_cfa});
			B32 variadic = tree.body.func->variadic;
			B32 children = variadic || hasDies(tree, 0);
			emit(DW_TAG_subprogram, children);
			scopeChildren(tree, 0);
			if(children) endChildren(variadic);
		}

		// what inlined copies point at, names and types without code
		void DieWriter::abstractDie(const DebugFunc* f) {
			describeFunc(*f);
			udata(DW_AT_inline, DW_INL_inlined);
			B32 children = !f->vars.empty() || f->variadic;
			dieOff[f] = emit(DW_TAG_subprogram, children);
			for(const UniquePtr<DebugVar>& v : f->vars) {
				describeVar(*v);
				dieOff[v.get()] = emit(varTag(*v));
			}
			if(children) endChildren(f->variadic);
		}

		void DieWriter::unit(const List<EncodedFunc>& funcs) {
			const DebugInfo& di = *mod.getDebugInfo();
			le::put32(info, 0);							 // unit_length
			info.insert(info.end(), {5, 0}); // version
			info.insert(info.end(), {DW_UT_compile, kPtrBytes});
			U32 abbrevSym = obj.sectionSymbol(ObjectFile::DebugAbbrev);
			obj.addReloc(ObjectFile::DebugInfo, (U32)info.size(), abbrevSym, RelocKind::Abs32, 0);
			le::put32(info, 0);
			string(DW_AT_producer, di.producer);
			udata(DW_AT_language, DW_LANG_C99);
			string(DW_AT_name, di.files[0]);
			string(DW_AT_comp_dir, di.compDir);
			pcRanges({{0, obj.sectionSize(ObjectFile::Text)}}, 0);
			U32 lineSym = obj.sectionSymbol(ObjectFile::DebugLine);
			reloc(DW_AT_stmt_list, DW_FORM_sec_offset, lineSym, 0);
			emit(DW_TAG_compile_unit, DW_CHILDREN_yes);

			unitHeader(rnglists);
			unitHeader(loclists);
			for(const DebugVar& g : di.globals) globalDie(g);
			for(const EncodedFunc& func : funcs)
				if(func.fn->getDebug()) funcDie(func);
			for(U32 i = 0; i < pendingFuncs.size(); ++i) abstractDie(pendingFuncs[i]);
			// types last, emitting one may queue more
			for(U32 i = 0; i < pendingTypes.size(); ++i) typeDie(pendingTypes[i]);
			info.push_back(0);
			abbrev.push_back(0);

			for(const auto& [at, target] : refs) le::patch32(info, at, dieOff[target]);
			le::patch32(info, 0, (U32)info.size() - 4);
			le::patch32(rnglists, 0, (U32)rnglists.size() - 4);
			le::patch32(loclists, 0, (U32)loclists.size() - 4);
		}

		// the header_length of the line table and the offset_entry_count of the lists come last
		void unitHeader(List<U8>& out) {
			le::put32(out, 0);										 // unit_length
			out.insert(out.end(), {5, 0});				 // version
			out.insert(out.end(), {kPtrBytes, 0}); // address_size, segment_selector_size
			le::put32(out, 0);
		}

		void writeLineSequence(List<U8>& out, const EncodedFunc& func, ObjectFile& obj) {
			out.insert(out.end(), {0, 1 + kPtrBytes, DW_LNE_set_address});
			U32 textSym = obj.sectionSymbol(ObjectFile::Text);
			U32 at = (U32)out.size();
			obj.addReloc(ObjectFile::DebugLine, at, textSym, RelocKind::Abs64, func.textOff);
			le::put64(out, 0);
			LineRow prev = {0, {1, 1, 0}}; // the state machine starts at file 1, line 1, column 0
			for(const LineRow& row : func.lines) {
				out.push_back(DW_LNS_advance_pc);
				le::uleb(out, row.at - prev.at);
				out.push_back(DW_LNS_set_file);
				le::uleb(out, row.loc.file);
				out.push_back(DW_LNS_set_column);
				le::uleb(out, row.loc.col);
				out.push_back(DW_LNS_advance_line);
				le::sleb(out, (I64)row.loc.line - (I64)prev.loc.line);
				out.push_back(DW_LNS_copy);
				prev = row;
			}
			out.push_back(DW_LNS_advance_pc);
			le::uleb(out, func.size - prev.at);
			out.insert(out.end(), {0, 1, DW_LNE_end_sequence});
		}

		void writeLineTable(const DebugInfo& di, const List<EncodedFunc>& funcs, ObjectFile& obj) {
			List<U8>& out = obj.bytesOf(ObjectFile::DebugLine);
			unitHeader(out);
			U32 headerStart = (U32)out.size();
			out.insert(out.end(), std::begin(kLineHeader), std::end(kLineHeader));
			out.insert(out.end(), std::begin(kDirectoryFormat), std::end(kDirectoryFormat));
			le::putString(out, di.compDir);
			out.insert(out.end(), std::begin(kFileFormat), std::end(kFileFormat));
			le::uleb(out, di.files.size());
			for(const String& f : di.files) {
				le::putString(out, f);
				out.push_back(0);
			}
			le::patch32(out, headerStart - 4, (U32)out.size() - headerStart);
			for(const EncodedFunc& func : funcs)
				if(func.fn->getDebug() && !func.lines.empty()) writeLineSequence(out, func, obj);
			le::patch32(out, 0, (U32)out.size() - 4);
		}

		void cfiOp(List<U8>& out, const CfiOp& op) {
			if(op.kind == CfiOp::Kind::DefCfa) {
				out.insert(out.end(), {DW_CFA_def_cfa, (U8)op.reg});
				le::uleb(out, (U64)op.value);
				return;
			}
			assert(op.reg < 0x40 && op.value < 0 && "saved register out of DW_CFA_offset range");
			out.push_back(DW_CFA_offset | (U8)op.reg);
			le::uleb(out, (U64)(-op.value / kPtrBytes)); // factored by the cie data alignment
		}

		// pads a record with DW_CFA_nop to the pointer size and patches its length
		void closeRecord(List<U8>& out, U32 start) {
			le::padTo(out, start + alignUp(out.size() - start, kPtrBytes));
			le::patch32(out, start, (U32)(out.size() - start - 4));
		}

		void advanceCfa(List<U8>& out, U32 delta) {
			if(delta == 0) return;
			if(delta < 0x40) {
				out.push_back(DW_CFA_advance_loc | (U8)delta);
				return;
			}
			out.push_back(DW_CFA_advance_loc4);
			le::put32(out, delta);
		}

		void writeFde(List<U8>& out, const EncodedFunc& func, ObjectFile& obj) {
			U32 start = (U32)out.size();
			le::put32(out, 0);
			le::put32(out, start + 4); // back to the cie at 0
			U32 textSym = obj.sectionSymbol(ObjectFile::Text);
			U32 at = (U32)out.size();
			obj.addReloc(ObjectFile::EhFrame, at, textSym, RelocKind::Pc32, func.textOff);
			le::put32(out, 0);
			le::put32(out, func.size);
			out.push_back(0); // augmentation data length
			U32 cfaAt = 0;
			for(const CfiOp& op : func.cfi) {
				advanceCfa(out, op.at - cfaAt);
				cfaAt = op.at;
				cfiOp(out, op);
			}
			closeRecord(out, start);
		}

		void writeEhFrame(const List<EncodedFunc>& funcs, ObjectFile& obj) {
			List<U8>& out = obj.bytesOf(ObjectFile::EhFrame);
			le::put64(out, 0); // length, cie id
			out.insert(out.end(), std::begin(kCieHeader), std::end(kCieHeader));
			// on entry the cfa is just above the return address
			cfiOp(out, {0, CfiOp::Kind::DefCfa, kDwarfSp, kPtrBytes});
			cfiOp(out, {0, CfiOp::Kind::Offset, kDwarfRa, -(I32)kPtrBytes});
			closeRecord(out, 0);
			for(const EncodedFunc& func : funcs) writeFde(out, func, obj);
		}
	} // namespace detail

	B32 VarLoc::operator==(const VarLoc& o) const {
		return kind == o.kind && reg == o.reg && value == o.value;
	}

	void writeDwarf(const Module& mod, const List<EncodedFunc>& funcs, ObjectFile& obj) {
		if(!funcs.empty()) detail::writeEhFrame(funcs, obj);
		const DebugInfo* di = mod.getDebugInfo();
		if(!di) return;
		detail::DieWriter(mod, obj).unit(funcs);
		detail::writeLineTable(*di, funcs, obj);
	}
} // namespace rat
