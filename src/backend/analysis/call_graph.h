// direct call graph of a module: its call cycles and a bottom-up function order (callees
// before callers), both from tarjan's strongly connected components

#pragma once

#include "core.h"

namespace rat {
	struct Function;
	struct Module;

	struct CallGraph {
		void build(Module& m);
		Function* lookup(const String& name) const; // a function of the module, or null
		// on a call cycle (or calls itself)
		B32 isCyclic(const Function* fn) const { return cyclic.count(fn) != 0; }
		// internal and referenced once, only valid when asked for a direct call of fn
		B32 hasSingleCallSite(const Function* fn) const;
		const List<Function*>& bottomUp() const { return order; } // every function, callees first
	private:
		void findComponents();
		void popComponent(U32 v);
	private:
		List<Function*> funcs;
		List<List<U32>> callees; // per function, indices into funcs
		Map<String, Function*> byName;
		Set<const Function*> cyclic;
		Map<String, U32> references; // calls and address uses per symbol
		List<Function*> order;
		List<U32> index, low, stack; // tarjan state
		List<U8> onStack;
	};
} // namespace rat
