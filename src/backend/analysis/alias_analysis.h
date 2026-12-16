// alias analysis: decide whether two memory accesses may, must, or never
// refer to overlapping storage, on AddrCache addresses. Used by MemoryOpt and the scheduler
//
// references:
// - F. Chow, S. Chan, S.-M. Liu, R. Lo and M. Streich, "Effective
//   Representation of Aliases and Indirect Memory Operations in SSA Form",
//   Compiler Construction (CC), 1996

#ifndef RAT_ANALYSIS_ALIASANALYSIS_H
#define RAT_ANALYSIS_ALIASANALYSIS_H

#include "analysis/address.h"
#include "core.h"
#include "ir/function.h"

namespace rat {
	struct Node;

	enum class AliasResult {
		NoAlias,
		MayAlias,
		MustAlias
	};

	struct AliasAnalysis {
		static constexpr U32 kMaxCarryCone = 32; // cone nodes mayCarryRestrict walks per address term
		AliasAnalysis(U32 pointerBytes, U64 restrictParams, U32 idBound);
		// a size of 0 is unknown
		AliasResult alias(Node* addrA, U32 sizeA, Node* addrB, U32 sizeB) const;
		U32 getAccessSize(const Node* access) const; // byte size of a load or store, else 0
		Addr addr(Node* ptr) const { return addrs.get(ptr); }
		// object identity, independent of any offset
		static B32 isIdentified(const Node* n); // an Alloc or a Global
		static I32 paramIndex(const Node* n);		// parameter of a Start projection, else -1
		static B32 isRestrictParam(I32 index, U64 restricts);
		static B32 mayCarryRestrict(List<const Node*> work, U64 restricts, U32 cap);
		static U64 restrictFacts(const Function& fn);
	private:
		U32 ptrBytes;
		mutable AddrCache addrs;
	};
} // namespace rat

#endif
