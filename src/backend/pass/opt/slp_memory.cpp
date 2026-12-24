#include "pass/opt/slp_memory.h"

namespace rat {
	namespace detail {
		B32 isMemoryEffect(const Node* node) {
			return isa<CallNode>(node) || isa<AsmNode>(node) || isa<StoreNode>(node) ||
						 isa<PhiNode>(node);
		}

		void addOnce(List<Node*>& nodes, Node* node) {
			if(!std::count(nodes.begin(), nodes.end(), node)) nodes.push_back(node);
		}
	} // namespace detail

	SlpMemory::SlpMemory(AddrCache&& addrs, U32 ptrBytes)
	: addrs(std::move(addrs)),
		ptrBytes(ptrBytes) {}

	SlpMemory::StoreAccess SlpMemory::accessOf(StoreNode* store) {
		return {store, addrs.get(store->getPointer()), byteSize(store->getValue()->getType())};
	}

	void SlpMemory::noteChainStore(StoreNode* store) {
		Addr addr = addrs.get(store->getPointer());
		chainObjects.insert(addr.object);
	}

	LoadNode* SlpMemory::findLoad(const LoadNode* like, const Addr& addr) {
		LoadIndex& index = loadsOn(like->getMemory());
		auto entry = index.find(keyOf(like, addr));
		if(entry == index.end()) return nullptr;
		// Rolled back loads have no users, and a packed store may have changed the state
		for(LoadNode* load : entry->second)
			if(load->hasUsers() && load->getMemory() == like->getMemory()) return load;
		return nullptr;
	}

	// A large block can read one state all over, so we scan its users once
	SlpMemory::LoadIndex& SlpMemory::loadsOn(const Node* state) {
		auto [entry, isNew] = loadsOnState.try_emplace(state);
		if(isNew)
			for(LoadNode* load : usersOfType<LoadNode>(state)) indexLoad(load);
		return entry->second;
	}

	void SlpMemory::indexLoad(LoadNode* load) {
		auto entry = loadsOnState.find(load->getMemory());
		if(entry == loadsOnState.end()) return;
		Addr addr = addrs.get(load->getPointer()); // of volatile loads too, the order matters
		if(!load->isVolatile()) entry->second[keyOf(load, addr)].push_back(load);
	}

	SlpMemory::LoadKey SlpMemory::keyOf(const LoadNode* load, const Addr& addr) {
		return {load->getType(), load->getControl(), addr.group, addr.offset};
	}

	// Overlap with another group is unproven, assume no stall
	B32 SlpMemory::writesPart(const StoreAccess& store, const Addr& loaded, U32 bytes) {
		const Addr& stored = store.addr;
		if(stored.group != loaded.group) return false;
		if(stored.offset > loaded.offset) return true;
		return stored.offset + store.size < loaded.offset + bytes;
	}

	// Store forwarding fails if the nearest overlapping store writes only part of the load
	B32 SlpMemory::forwardStalls(LoadNode* first, U32 bytes) {
		Addr loaded = addrs.get(first->getPointer());
		Node* state = first->getMemory();
		for(U32 hops = 0; hops < kMaxHops; ++hops) {
			PhiNode* phi = dyn_cast<PhiNode>(state);
			if(phi && phi->getRegion()->isLoopHeader()) {
				state = phi->getValue(0); // the first iteration reads the entry state
				continue;
			}
			StoreNode* store = dyn_cast<StoreNode>(state);
			if(!store) return callWrites(state, loaded.object);
			StoreAccess above = accessOf(store);
			if(!disjoint(loaded, bytes, above.addr, above.size)) return writesPart(above, loaded, bytes);
			state = store->getMemory();
		}
		return false;
	}

	// The call likely fills an out parameter, with stores of unknown width
	B32 SlpMemory::callWrites(const Node* state, U32 object) {
		const ProjNode* proj = dyn_cast<ProjNode>(state);
		if(!proj || !object || chainObjects.count(object)) return false;
		const CallNode* call = dyn_cast<CallNode>(proj->getProducer());
		if(!call) return false;
		for(U32 i = 0; i < call->getArgCount(); ++i) {
			Node* arg = call->getArg(i);
			if(arg->getType()->isPtr() && addrs.get(arg).object == object) return true;
		}
		return false;
	}

	B32 SlpMemory::callFollows(List<Node*> states) {
		for(U32 i = 0; i < states.size(); ++i) {
			for(Node* effect : effectsOn(states[i])) {
				if(states.size() > kMaxHops) return true; // too many, assume a call
				if(isa<CallNode>(effect) || isa<AsmNode>(effect)) return true;
				detail::addOnce(states, effect);
			}
		}
		return states.size() > kMaxHops;
	}

	const List<Node*>& SlpMemory::effectsOn(const Node* state) {
		auto [entry, isNew] = effectsOnState.try_emplace(state);
		if(isNew)
			for(Node* user : state->getUsers())
				if(detail::isMemoryEffect(user)) entry->second.push_back(user);
		return entry->second;
	}
} // namespace rat
