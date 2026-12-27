// dead function elimination, drops internal ('static') functions that are not
// called directly and whose address is not taken. Functions with external linkage
// are always kept. Removals iterate to a fixpoint, so a function used only by
// removed functions is removed too.

#pragma once

#include "core.h"
#include "pass/pass.h"

namespace rat {
	struct DeadFuncElimPass : Pass {
		B32 run(Module& module, const TargetInfo& target) override;
	private:
		const List<String>& referencesOf(Function& fn, Set<String>& scratch);
	private:
		Map<const Function*, Pair<U64, List<String>>> refCache;
	};
} // namespace rat
