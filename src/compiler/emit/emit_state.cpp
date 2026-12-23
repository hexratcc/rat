#include "emit/emit_state.h"

namespace rat::cc {
	Failed Diagnostics::fail(const String& m) {
		if(failed) return {};
		message = m + " [@" + std::to_string(offset);
		if(!function.empty()) message += " in " + function;
		message += "]";
		failed = true;
		return {};
	}

	DryRunDiag::DryRunDiag(Diagnostics& current)
	: diag(current),
		saved(std::exchange(current, {})) {}

	const String& Symbols::resolveAlias(const String& name) const {
		auto it = aliases.find(name);
		return it == aliases.end() ? name : it->second;
	}

	void GlobalData::setReloc(U32 off, const String& sym, I64 add) {
		for(Reloc& r : relocs)
			if(r.offset == off) {
				r = Reloc{off, sym, add};
				return;
			}
		relocs.push_back(Reloc{off, sym, add});
	}

	void GlobalData::dropRelocs(U32 off, U32 size) {
		U32 kept = 0;
		for(const Reloc& r : relocs)
			if(r.offset < off || r.offset >= off + size) relocs[kept++] = r;
		relocs.resize(kept);
	}
} // namespace rat::cc
