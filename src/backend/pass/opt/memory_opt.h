// memory optimization: redundant-load elimination and store-to-load
// forwarding over the explicit memory-state edges of the SON,
// disambiguated by AliasAnalysis
//
// references:
// - C. Click and M. Paleczny, "A Simple Graph-Based Intermediate
//   Representation", ACM SIGPLAN Workshop on IRs, 1995 (memory as a value)
// - F. Chow, S. Chan, S.-M. Liu, R. Lo and M. Streich, "Effective
//   Representation of Aliases and Indirect Memory Operations in SSA Form",
//   Compiler Construction (CC), 1996

#ifndef RAT_PASS_OPT_MEMORYOPT_H
#define RAT_PASS_OPT_MEMORYOPT_H

#include "analysis/alias_analysis.h"
#include "core.h"
#include "hash.h"
#include "pass/pass.h"

namespace rat {
	struct Schedule;

	struct MemoryOptPass : FunctionPass {
		U32 runOnFunction(Function& fn, const TargetInfo& target) override;
	private:
		U32 forwardStores(const AliasAnalysis& aa);
		U32 cseLoads(Function& fn, const AliasAnalysis& aa);
		U32 forwardLoopCarried(Function& fn, const AliasAnalysis& aa);

		// store-chain walk cap. Unbounded it is O(loads * chain) and blows up on huge by-value
		// struct copies, hitting the cap only forgoes forwarding, still sound
		static constexpr U32 kMaxStoreWalk = 512;

		// skip back over stores that provably do not alias [addr, addr+size)
		static Node* effectiveDef(const AliasAnalysis& aa, Node* mem, Node* addr, U32 size, U32& hops);
		B32 precedes(const LoadNode* a, const LoadNode* b) const;
		B32 dominates(const Schedule& sched, LoadNode* a, LoadNode* b) const;
		struct DomOrder {
			const MemoryOptPass& pass;
			const Schedule& sched;
			B32 operator()(const LoadNode* a, const LoadNode* b) const;
			I32 depth(const LoadNode* l) const;
		};
		static B32 forwardable(const AliasAnalysis& aa, StoreNode* s, LoadNode* l, U32 size);

		struct ChainScan {
			StoreNode* store; // last must-alias store of matching size and type
			B32 clobbered;		// an aliasing store that cannot be forwarded intervenes
			B32 loops;				// the chain returns to the phi
		};
		static ChainScan scanPhiSide(const AliasAnalysis& aa, PhiNode* m, U32 side, LoadNode* l);
		static B32 loopInvariant(const AliasAnalysis& aa, PhiNode* m, U32 back, LoadNode* l);
	private:
		struct BucketKey {
			Node* def;
			Type* type;
			U32 group;
			I64 offset;
			U32 size;
			B32 operator==(const BucketKey& o) const {
				return def == o.def && type == o.type && group == o.group && offset == o.offset &&
							 size == o.size;
			}
		};

		struct BucketKeyHash {
			U64 operator()(const BucketKey& k) const {
				U64 h = kFnvBasis;
				hashMix(h, reinterpret_cast<U64>(k.def));
				hashMix(h, reinterpret_cast<U64>(k.type));
				hashMix(h, k.group);
				hashMix(h, (U64)k.offset);
				hashMix(h, k.size);
				return h;
			}
		};
	private:
		List<LoadNode*> loads;
		List<Node*> defs;
		List<U32> chainHops;
		std::unordered_map<BucketKey, List<LoadNode*>, BucketKeyHash> buckets;
	};
} // namespace rat

#endif
