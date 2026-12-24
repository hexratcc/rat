// the first lookup of a pointer fixes its address group and slp changes the graph, so the order
// of lookups matters

#pragma once

#include "core.h"
#include "hash.h"

#include "analysis/address.h"
#include "ir/node.h"
#include "ir/type.h"

#include <tuple>

namespace rat {
	namespace detail {
		B32 isMemoryEffect(const Node* node);
		void addOnce(List<Node*>& nodes, Node* node);
	} // namespace detail

	struct SlpMemory {
		static constexpr U32 kMaxHops = 16; // states per walk

		struct StoreAccess {
			StoreNode* store = nullptr;
			Addr addr;
			U32 size = 0;
		};
	public:
		SlpMemory() = default;
		SlpMemory(AddrCache&& addrs, U32 ptrBytes);

		U32 byteSize(const Type* type) const { return type->byteSize(ptrBytes); }
		Addr addrOf(Node* pointer) { return addrs.get(pointer); }
		StoreAccess accessOf(StoreNode* store);
		void noteChainStore(StoreNode* store);

		LoadNode* findLoad(const LoadNode* like, const Addr& addr);
		void indexLoad(LoadNode* load);
		void forgetLoads() { loadsOnState.clear(); }

		B32 forwardStalls(LoadNode* first, U32 bytes);
		B32 callFollows(List<Node*> states);
	private:
		using LoadKey = std::tuple<const Type*, const Node*, U32, I64>;
		struct LoadKeyHash {
			U64 operator()(const LoadKey& key) const {
				const auto& [type, control, group, offset] = key;
				U64 hash = kFnvBasis;
				hashMix(hash, type->getUid());
				hashMix(hash, control->getId());
				hashMix(hash, group);
				hashMix(hash, (U64)offset);
				return hash;
			}
		};
		using LoadIndex = std::unordered_map<LoadKey, List<LoadNode*>, LoadKeyHash>;
	private:
		LoadIndex& loadsOn(const Node* state);
		static LoadKey keyOf(const LoadNode* load, const Addr& addr);
		static B32 writesPart(const StoreAccess& store, const Addr& loaded, U32 bytes);
		B32 callWrites(const Node* state, U32 object);
		const List<Node*>& effectsOn(const Node* state);
	private:
		AddrCache addrs;
		U32 ptrBytes = 8;
		Set<U32> chainObjects;
		Map<const Node*, LoadIndex> loadsOnState;
		Map<const Node*, List<Node*>> effectsOnState; // only for reductions, they change no effects
	};
} // namespace rat
