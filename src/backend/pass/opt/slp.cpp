#include "pass/opt/slp.h"

#include "target/target.h"

#include <ostream>

namespace rat {
	namespace detail {
		enum TypeBit : TypeSet {
			kInt8 = 1,
			kInt16 = 2,
			kInt32 = 4,
			kInt64 = 8,
			kFloat32 = 16,
			kFloat64 = 32,
			kPtr = 64,
			kInt32Int64 = kInt32 | kInt64,
			kFloat = kFloat32 | kFloat64,
			kNarrow = kInt8 | kInt16,
		};

		constexpr U32 kValueInput = 3; // of a store

		// An empty set accepts any type
		struct LaneRule {
			Opcode first, last; // inclusive
			TypeSet laneTypes;
			TypeSet inputTypes; // of input 0
		};

		// clang-format off
		constexpr LaneRule kLaneRules[] = {
			{Opcode::Add,     Opcode::Sub,     kInt32Int64, 0},
			{Opcode::Mul,     Opcode::Mul,     kInt32,      0},                // pmulld, i32 only
			{Opcode::And,     Opcode::LShr,    kInt32Int64, 0},                // logic, shl, lshr
			{Opcode::AShr,    Opcode::AShr,    kInt32,      0},                // psrad, no i64 sar
			{Opcode::FAdd,    Opcode::FDiv,    kFloat,      0},
			{Opcode::FNeg,    Opcode::FAbs,    kFloat,      0},                // fneg, sqrtps/pd, fabs
			{Opcode::Neg,     Opcode::Not,     kInt32Int64, 0},                // psub from 0, pxor of -1
			{Opcode::Eq,      Opcode::Ne,      0,           kInt32Int64},      // pcmpeqd/q
			{Opcode::Slt,     Opcode::Ule,     0,           kInt32},           // pcmpgtd, pminud
			{Opcode::FEq,     Opcode::FGe,     0,           kFloat},           // cmpps/pd
			{Opcode::SExt,    Opcode::ZExt,    kInt32Int64, kNarrow | kInt32}, // pmovsx/zx
			{Opcode::Trunc,   Opcode::Trunc,   kNarrow,     kInt32},           // pshufb
			{Opcode::SIToFP,  Opcode::SIToFP,  kFloat,      kInt32},           // cvtdq2ps/pd
			{Opcode::FPToSI,  Opcode::FPToSI,  kInt32,      kFloat},           // cvttps2dq/pd2dq
			{Opcode::FPExt,   Opcode::FPExt,   kFloat64,    kFloat32},         // cvtps2pd
			{Opcode::FPTrunc, Opcode::FPTrunc, kFloat32,    kFloat64},         // cvtpd2ps
			{Opcode::Select,  Opcode::Select,  kInt32Int64 | kFloat, 0},       // blendv, pminsd, minps
		};
		// clang-format on

		TypeSet typeBits(const Type* type) {
			if(type->isPtr()) return kPtr;
			if(type->isInt(8)) return kInt8;
			if(type->isInt(16)) return kInt16;
			if(type->isInt(32)) return kInt32;
			if(type->isInt(64)) return kInt64;
			if(!type->isFloat()) return 0;
			if(type->getFloatWidth() == 32) return kFloat32;
			if(type->getFloatWidth() == 64) return kFloat64;
			return 0;
		}

		B32 accepts(TypeSet types, const Type* type) { return !types || types & typeBits(type); }

		B32 hasRule(const Node* lane) {
			Opcode op = lane->getOpcode();
			for(const LaneRule& rule : kLaneRules) {
				if(op < rule.first || op > rule.last) continue;
				if(!accepts(rule.laneTypes, lane->getType())) continue;
				return accepts(rule.inputTypes, lane->getInput(0)->getType());
			}
			return false;
		}

		// A scalar shift wraps the amount, an SSE shift does not
		B32 shiftsPastWidth(const Node* shift) {
			const ConstantNode* amount = dyn_cast<ConstantNode>(shift->getInput(1));
			return amount && (U64)amount->getValue() >= shift->getType()->getIntWidth();
		}

		// A shift amount stays scalar
		U32 packedInputCount(Opcode op) {
			if(isShiftOpcode(op)) return 1;
			return (U32)getOpcodeInfo(op).minInputs;
		}

		I32 opCost(const Node* node) {
			const Type* type = node->getType();
			Opcode op = node->getOpcode();
			// pshufb and a mask load. Scalar truncs are free, so we take back their gain
			if(op == Opcode::Trunc) return 2 + (I32)type->getVecLanes();
			// See emitByteShift and emitByteMul
			if(type->getVecElement()->isInt(8)) {
				if(op == Opcode::Mul) return 8;
				if(op == Opcode::AShr) return 6;
				if(isShiftOpcode(op)) return 3;
			}
			// A variable amount moves to xmm
			if(isShiftOpcode(op) && !isa<ConstantNode>(node->getInput(1))) return 2;
			return 1;
		}

		// Same test as fromPool in emitPack
		B32 needsPoolLoad(NodeSpan lanes) {
			if(isa<ConstantNode>(lanes[0])) return true;
			for(Node* lane : lanes) {
				const ConstantNode* constant = dyn_cast<ConstantNode>(lane);
				if(constant && constant->getValue() != 0) return true;
			}
			return false;
		}

		B32 isMinMax(const Node* node) {
			const SelectNode* select = dyn_cast<SelectNode>(node);
			if(!select) return false;
			const Node* compare = select->getCondition();
			Opcode op = compare->getOpcode();
			if(!isFloatOrderOpcode(op) && !isIntOrderOpcode(op)) return false;
			if(compare->getUsers().size() != 1) return false;
			return armsAreOperands(compare, select->getTrue(), select->getFalse());
		}

		B32 feedsMinMax(const Node* compare) {
			NodeSpan users = compare->getUsers();
			return users.size() == 1 && isMinMax(users[0]);
		}

		B32 isSameStep(const Node* node, const Node* root) {
			if(node->getOpcode() != root->getOpcode()) return false;
			if(node->getType() != root->getType()) return false;
			if(!isa<SelectNode>(root)) return true;
			if(!isMinMax(node)) return false;
			if(node->getInput(0)->getOpcode() != root->getInput(0)->getOpcode()) return false;
			return picksCompareLhs(node) == picksCompareLhs(root);
		}

		B32 isReductionRoot(const Node* root) {
			if(!(typeBits(root->getType()) & (kInt32Int64 | kFloat))) return false;
			if(!root->hasUsers()) return false;
			B32 packsAsMinMax = isMinMax(root) && hasRule(root->getInput(0));
			// No fsub or fdiv, their fold raises extra flags
			if(!root->isCommutative() && !packsAsMinMax) return false;
			if(!hasRule(root)) return false;
			for(Node* user : root->getUsers())
				if(isSameStep(user, root)) return false;
			return true;
		}

		// The low bits depend only on the low bits of the inputs. Right shifts are special, see
		// isDemotable
		B32 isNarrowable(Opcode op) {
			return (op >= Opcode::Add && op <= Opcode::Mul) || (op >= Opcode::And && op <= Opcode::AShr);
		}

		B32 isDemotable(const Node* lane, const Node* wide0) {
			if(lane->getOpcode() != Opcode::Trunc) return false;
			const Node* wide = lane->getInput(0);
			Opcode op = wide->getOpcode();
			if(!isNarrowable(op) || wide->getUsers().size() != 1) return false;
			if(op != wide0->getOpcode() || wide->getType() != wide0->getType()) return false;
			if(!isShiftOpcode(op)) return true;
			const ConstantNode* amount = dyn_cast<ConstantNode>(wide->getInput(1));
			if(!amount || amount != wide0->getInput(1)) return false;
			if((U64)amount->getValue() >= lane->getType()->getIntWidth()) return false;
			if(op == Opcode::Shl) return true;
			Opcode extend = wide->getInput(0)->getOpcode();
			return isExtendOpcode(extend) && extend == wide0->getInput(0)->getOpcode();
		}

		// A right shift of a sext is an ashr on the narrow lanes, of a zext an lshr
		Opcode narrowOpcode(const Node* wide) {
			Opcode op = wide->getOpcode();
			if(op != Opcode::LShr && op != Opcode::AShr) return op;
			if(wide->getInput(0)->getOpcode() == Opcode::SExt) return Opcode::AShr;
			return Opcode::LShr;
		}

		B32 readSameState(const LoadNode* a, const LoadNode* b) {
			return a->getMemory() == b->getMemory() && a->getControl() == b->getControl();
		}
	} // namespace detail

	void SlpPass::printStats(const Module&, std::ostream& os) const {
		os << "slp: windows " << packedWindows << " reductions " << packedReductions << "\n";
	}

	U32 SlpPass::runOnFunction(Function& function, const TargetInfo& target) {
		U32 packsBefore = packedWindows + packedReductions;
		handoff = LoadCanonPass::takeHandoff(function);
		memory = SlpMemory(std::move(handoff.addrs), target.getPointerSizeInBytes());
		packer = SlpPacker(&function, &memory);
		packStores();
		function.eliminateDeadNodes();
		// Walk a copy, packing adds nodes
		List<Node*> nodes(function.begin(), function.end());
		for(Node* node : nodes) packReduction(node);
		function.eliminateDeadNodes();
		return packedWindows + packedReductions - packsBefore;
	}

	void SlpPass::packStores() {
		for(const LoadCanonPass::Chain& chain : handoff.chains)
			for(StoreNode* store : chain) memory.noteChainStore(store);
		keepsHoists.assign(handoff.chains.size(), false);
		for(U32 c = 0; c < handoff.chains.size(); ++c)
			if(packChain(handoff.chains[c])) keepsHoists[c] = true; // keepLaneHoists sets more
		LoadCanonPass::unhoistLoads(handoff.hoists, keepsHoists);
		memory.forgetLoads(); // unhoisted loads changed their state
	}

	// A stretch is a run of disjoint stores nothing reads in between, so they can reorder
	B32 SlpPass::packChain(const LoadCanonPass::Chain& chain) {
		U32 windowsBefore = packedWindows;
		Stretch stretch;
		for(StoreNode* store : chain) {
			StoreAccess next = memory.accessOf(store);
			if(!joins(next, stretch)) packStretch(stretch);
			stretch.push_back(next);
		}
		packStretch(stretch);
		return packedWindows != windowsBefore;
	}

	B32 SlpPass::joins(const StoreAccess& next, const Stretch& stretch) {
		if(stretch.empty()) return true;
		if(stretch.size() >= kMaxStretch) return false;
		if(stretch.back().store->getUsers().size() != 1) return false;
		for(const StoreAccess& member : stretch)
			if(!disjoint(next.addr, next.size, member.addr, member.size)) return false;
		return true;
	}

	void SlpPass::packStretch(Stretch& stretch) {
		packer.clearVectors(); // packs of one stretch share vectors
		std::sort(stretch.begin(), stretch.end(), byAddress);
		for(U32 start = 0; start < stretch.size();) {
			U32 count = countAdjacent(stretch, start);
			// Lane counts are powers of two
			count = 1u << (63 - countLeadingZeros64(count));
			while(count > 1) {
				if(packWindow(&stretch[start], count)) break;
				count /= 2;
			}
			start += count;
		}
		stretch.clear();
	}

	B32 SlpPass::byAddress(const StoreAccess& a, const StoreAccess& b) {
		return std::pair(a.addr.group, a.addr.offset) < std::pair(b.addr.group, b.addr.offset);
	}

	U32 SlpPass::countAdjacent(const Stretch& stretch, U32 start) {
		const StoreAccess& first = stretch[start];
		if(!detail::typeBits(first.store->getValue()->getType())) return 1;
		U32 maxCount = std::min(SlpPacker::kVecBytes / first.size, (U32)stretch.size() - start);
		U32 count = 1;
		for(; count < maxCount; ++count) {
			const Addr& addr = stretch[start + count].addr;
			if(addr.group != first.addr.group) break;
			if(addr.offset != first.addr.offset + count * first.size) break;
		}
		return count;
	}

	B32 SlpPass::packWindow(const StoreAccess* window, U32 count) {
		Lanes values;
		DeadSet stores;
		for(U32 i = 0; i < count; ++i) {
			values.push_back(window[i].store->getValue());
			stores.insert(window[i].store);
		}
		Pack pack = packer.tryPack({values}, std::move(stores));
		I32 storesSaved = (I32)count - 1;
		if(!pack.complete || storesSaved + pack.gain < kMinProfit) {
			packer.dropPack();
			return false;
		}
		window[0].store->setInput(detail::kValueInput, pack.tupleVectors[0]);
		for(U32 i = 1; i < count; ++i) {
			StoreNode* store = window[i].store;
			store->replaceAllUsesWith(store->getMemory());
			store->clearInputs(); // a store with no control is dead
		}
		if(!handoff.hoists.empty()) keepLaneHoists();
		++packedWindows;
		return true;
	}

	void SlpPass::keepLaneHoists() {
		const List<U32>& movedChains = handoff.movedChains;
		for(Node* lane : packer.loadedLanes()) {
			if(lane->getId() >= movedChains.size()) continue;
			U32 chain = movedChains[lane->getId()]; // 1 + chain, 0 if unmoved
			if(chain) keepsHoists[chain - 1] = true;
		}
	}

	void SlpPass::packReduction(Node* root) {
		if(!detail::isReductionRoot(root)) return;
		Reduction reduction = reductionAt(root);
		List<Lanes> tuples = termTuples(reduction);
		if(tuples.empty()) return;
		packer.clearVectors();
		DeadSet steps(reduction.steps.begin(), reduction.steps.end());
		Pack pack = packer.tryPack(tuples, std::move(steps));
		if(!pays(pack, reduction)) {
			packer.dropPack();
			return;
		}
		U32 packedTerms = (U32)tuples.size() * reduction.laneCount;
		NodeSpan leftovers(reduction.terms.begin() + packedTerms, reduction.terms.size() - packedTerms);
		root->replaceAllUsesWith(packer.foldLanes(root, pack.tupleVectors, leftovers));
		++packedReductions;
	}

	B32 SlpPass::pays(const Pack& pack, const Reduction& reduction) const {
		if(!pack.complete) return false;
		I32 laneCount = (I32)reduction.laneCount;
		I32 stepsSaved = (I32)pack.tupleVectors.size() * (laneCount - 1);
		// A shuffle and an op per round, then an extract
		I32 rounds = laneCount / 2;
		I32 foldCost = 2 * rounds + 1;
		I32 gain = pack.gain + stepsSaved - foldCost;
		if(!reduction.root->getType()->isFloat() && gain >= kMinProfit) return true;
		return gain >= kMinReduceProfit && !packer.loadsBeforeCall();
	}

	SlpPass::Reduction SlpPass::reductionAt(Node* root) const {
		if(root->getType()->isFloat()) return floatReduction(root);
		Reduction reduction;
		reduction.root = root;
		reduction.laneCount = SlpPacker::kVecBytes / memory.byteSize(root->getType());
		flatten(reduction);
		return reduction;
	}

	// Floats do not reassociate, so we pack only the two operands. A 2-lane f32 repeats in the
	// upper lanes, so the fold raises no extra flags, see repeatsLanes
	SlpPass::Reduction SlpPass::floatReduction(Node* root) {
		Reduction reduction;
		reduction.root = root;
		reduction.laneCount = 2;
		reduction.steps = {root};
		Node* lhs = root->getInput(0);
		Node* rhs = root->getInput(1);
		if(SelectNode* select = dyn_cast<SelectNode>(root)) {
			reduction.steps.push_back(select->getCondition());
			lhs = select->getTrue();
			rhs = select->getFalse();
		}
		if(lhs->getOpcode() == rhs->getOpcode() && detail::hasRule(lhs)) reduction.terms = {lhs, rhs};
		return reduction;
	}

	void SlpPass::flatten(Reduction& reduction) {
		Node* root = reduction.root;
		// An inner step feeds only the next step, a min or max step also the next compare
		U32 stepUsers = 1;
		if(isa<SelectNode>(root)) stepUsers = 2;
		Terms& terms = reduction.terms;
		Terms todo;
		addStep(root, reduction.steps, todo);
		while(!todo.empty()) {
			Node* node = todo.back();
			todo.pop_back();
			B32 isStep = detail::isSameStep(node, root) && node->getUsers().size() == stepUsers;
			B32 hasRoom = terms.size() + todo.size() + 2 <= kMaxTerms; // a step adds two terms
			if(isStep && hasRoom)
				addStep(node, reduction.steps, todo);
			else
				terms.push_back(node);
		}
		std::reverse(terms.begin(), terms.end());
	}

	void SlpPass::addStep(Node* step, Terms& steps, Terms& todo) {
		steps.push_back(step);
		Node* left = step->getInput(0);
		Node* right = step->getInput(1);
		// Min and max chains run through the false arm
		if(SelectNode* select = dyn_cast<SelectNode>(step)) {
			steps.push_back(select->getCondition());
			left = select->getFalse();
			right = select->getTrue();
		}
		todo.push_back(left);
		todo.push_back(right);
	}

	List<SlpPass::Lanes> SlpPass::termTuples(const Reduction& reduction) {
		U32 laneCount = reduction.laneCount;
		List<Lanes> tuples(reduction.terms.size() / laneCount);
		for(U32 i = 0; i < tuples.size() * laneCount; ++i)
			tuples[i / laneCount].push_back(reduction.terms[i]);
		return tuples;
	}

	SlpPacker::SlpPacker(Function* fn, SlpMemory* memory)
	: fn(fn),
		memory(memory) {}

	SlpPacker::Pack SlpPacker::tryPack(const List<Lanes>& tuples, DeadSet dead) {
		packStart = (U32)vectors.size();
		budget = kMaxOps * (U32)tuples.size();
		Pack pack;
		for(const Lanes& tuple : tuples) {
			Node* node = vectorize(tuple);
			if(!node) pack.complete = false;
			pack.tupleVectors.push_back(node);
		}
		pack.gain = gainOfPack(dead);
		return pack;
	}

	I32 SlpPacker::gainOfPack(DeadSet& dead) const {
		I32 gain = 0;
		// Newest first, so users die before their operands
		for(U32 i = (U32)vectors.size(); i-- > packStart;) {
			for(Node* lane : vectors[i].lanes)
				if(markDead(lane, dead)) ++gain;
			gain -= vectors[i].cost;
		}
		return gain;
	}

	// We assume that other stores of a loaded value pack the same way
	B32 SlpPacker::markDead(Node* lane, DeadSet& dead) {
		NodeSpan users = lane->getUsers();
		if(users.size() > kMaxUsers) return false;
		for(U32 i = 0; i < users.size(); ++i) {
			if(dead.count(users[i])) continue;
			B32 isStored = isa<StoreNode>(users[i]) && lane->getUserSlot(i) == detail::kValueInput;
			if(!isa<LoadNode>(lane) || !isStored) return false;
		}
		return dead.insert(lane).second;
	}

	List<Node*> SlpPacker::loadedLanes() const {
		List<Node*> loaded;
		for(U32 i = packStart; i < vectors.size(); ++i) {
			const Vector& vec = vectors[i];
			if(isa<LoadNode>(vec.node) || isa<SplatNode>(vec.node))
				loaded.insert(loaded.end(), vec.lanes.begin(), vec.lanes.end());
		}
		return loaded;
	}

	// SysV saves no xmm register, so the vectors spill around a call
	B32 SlpPacker::loadsBeforeCall() const {
		List<Node*> states;
		for(const Vector& vec : vectors)
			if(LoadNode* load = dyn_cast<LoadNode>(vec.node)) detail::addOnce(states, load->getMemory());
		return memory->callFollows(std::move(states));
	}

	// A compare lane is a mask as wide as its operands
	Type* SlpPacker::laneType(const Node* lane) const {
		if(!isCompareOpcode(lane->getOpcode())) return lane->getType();
		return fn->types().getInt(8 * byteSize(lane->getInput(0)->getType()));
	}

	// The sources count through the lanes of first, then of second
	Node* SlpPacker::shuffle(Node* first, Node* second, const LaneIndices& sources) {
		assert(sources.size() <= ShuffleNode::kMaxLanes);
		U16 selector = 0;
		for(U32 i = 0; i < sources.size(); ++i)
			selector |= (U16)(sources[i] << (ShuffleNode::kSourceBits * i));
		return fn->make(Opcode::Shuffle, first->getType(), {first, second}, selector);
	}

	// Fold the lanes into lane 0:
	//   folded    a        b    c    d
	//             c        d    a    b      shuffle, half 2
	//   folded    a+c      b+d  .    .
	//             b+d      a+c  .    .      shuffle, half 1
	//   folded    a+c+b+d  .    .    .
	Node* SlpPacker::foldLanes(Node* root, const List<Node*>& termVectors, NodeSpan leftovers) {
		Node* folded = termVectors[0];
		for(U32 i = 1; i < termVectors.size(); ++i) folded = combine(root, folded, termVectors[i]);
		U32 laneCount = folded->getType()->getVecLanes();
		for(U32 half = laneCount / 2; half; half /= 2) {
			LaneIndices sources;
			for(U32 i = 0; i < laneCount; ++i) sources.push_back(i ^ half);
			Node* shuffled = shuffle(folded, folded, sources);
			folded = combine(root, folded, shuffled);
		}
		Node* result = fn->make(Opcode::Extract, root->getType(), {folded}, 0);
		for(Node* term : leftovers) result = combine(root, result, term);
		return result;
	}

	Node* SlpPacker::combine(Node* root, Node* a, Node* b) {
		SelectNode* select = dyn_cast<SelectNode>(root);
		if(!select) return fn->binary(root->getOpcode(), a, b);
		Node* compare = select->getCondition();
		Type* type = a->getType();
		Type* maskType = compare->getType();
		if(type->isVec()) maskType = vectorType(laneType(compare), type->getVecLanes());
		Node* lhs = a;
		Node* rhs = b;
		if(!picksCompareLhs(root)) std::swap(lhs, rhs);
		Node* mask = fn->make(compare->getOpcode(), maskType, {lhs, rhs});
		return fn->make(Opcode::Select, type, {mask, a, b});
	}

	Node* SlpPacker::vectorize(const Lanes& lanes) {
		if(Node* known = findVector(lanes)) return known;
		// Vectors are 4, 8 or 16 bytes, see opWidth
		U32 bytes = lanes.size() * byteSize(laneType(lanes[0]));
		if(bytes < 4 || bytes > kVecBytes) return nullptr;
		for(Node* lane : lanes)
			if(lane->getType() != lanes[0]->getType()) return nullptr;
		if(Node* load = wideLoad(lanes)) return load;
		U32 vectorsBefore = (U32)vectors.size();
		if(Node* narrow = demote(lanes)) return narrow;
		rollback(vectorsBefore); // a failed try leaves operand vectors
		if(Node* op = vectorOp(lanes)) return op;
		rollback(vectorsBefore);
		return gather(lanes);
	}

	Node* SlpPacker::findVector(const Lanes& lanes) {
		for(U32 i = (U32)vectors.size(); i-- > 0;) {
			const Vector& known = vectors[i];
			if(!(known.lanes == lanes)) continue;
			if(i >= packStart) return known.node;
			return addVector(lanes, known.node, 0); // free, but its lanes die for this pack too
		}
		return nullptr;
	}

	Node* SlpPacker::addVector(const Lanes& lanes, Node* node, I32 cost) {
		vectors.push_back({lanes, node, cost});
		return node;
	}

	// Nodes with a cost are ours, without inputs they die
	void SlpPacker::rollback(U32 keep) {
		while(vectors.size() > keep) {
			if(vectors.back().cost) vectors.back().node->clearInputs();
			vectors.pop_back();
		}
	}

	B32 SlpPacker::takeBudget() {
		if(!budget) return false;
		--budget;
		return true;
	}

	Node* SlpPacker::wideLoad(const Lanes& lanes) {
		if(!isa<LoadNode>(lanes[0])) return nullptr;
		LoadFrame frame;
		if(!placeLanes(lanes, frame)) return nullptr;
		if(frame.slots.allSame()) return splatLoad(lanes);
		if(!findWindows(frame)) return nullptr;
		B32 inOrder = lanes == frame.window(0);
		if(!inOrder && !frame.canShuffle()) return nullptr;
		if(memory->forwardStalls(frame.first(), frame.byteSize())) return nullptr;
		Node* low = windowLoad(frame.window(0));
		if(inOrder) return low;
		Node* high = low;
		if(frame.hasTwoWindows()) high = windowLoad(frame.window(1));
		LaneIndices sources;
		for(U32 slot : frame.slots) sources.push_back(slot - frame.start);
		return addVector(lanes, shuffle(low, high, sources), 1);
	}

	Node* SlpPacker::splatLoad(const Lanes& lanes) {
		LoadNode* lane0 = cast<LoadNode>(lanes[0]);
		Type* type = lane0->getType();
		if(byteSize(type) < 4) return nullptr; // no narrow splats, see emitVSplat
		// A new load, so the scheduler can put it next to its use
		LoadNode* load = loadLike(lane0, type);
		memory->indexLoad(load); // it may fill a hole when the lanes are dead
		Node* splat = fn->make(Opcode::Splat, vectorType(type, lanes.size()), {load});
		return addVector(lanes, splat, 1);
	}

	Node* SlpPacker::windowLoad(const Lanes& window) {
		LoadNode* first = cast<LoadNode>(window[0]);
		Type* type = vectorType(first->getType(), window.size());
		for(const Vector& vec : vectors) {
			LoadNode* load = dyn_cast<LoadNode>(vec.node);
			if(!load || load->getType() != type) continue;
			if(load->getPointer() != first->getPointer()) continue;
			if(detail::readSameState(load, first)) return addVector(window, load, 0);
		}
		return addVector(window, loadLike(first, type), 1);
	}

	LoadNode* SlpPacker::loadLike(LoadNode* load, Type* type) {
		Operands inputs = {load->getControl(), load->getMemory(), load->getPointer()};
		return cast<LoadNode>(fn->make(Opcode::Load, type, inputs));
	}

	B32 SlpPacker::placeLanes(const Lanes& lanes, LoadFrame& frame) {
		frame.lane0 = cast<LoadNode>(lanes[0]);
		frame.addr0 = memory->addrOf(frame.lane0->getPointer());
		frame.laneBytes = byteSize(frame.lane0->getType());
		frame.laneCount = lanes.size();
		for(Node* lane : lanes) {
			LoadNode* load = dyn_cast<LoadNode>(lane);
			if(!load) return false;
			// Look up even a load we reject, a later reduction may replace part of its address
			Addr addr = memory->addrOf(load->getPointer());
			if(!frame.place(load, addr)) return false;
		}
		return true;
	}

	// A window is a run of laneCount slots, lanes too far apart for one take two. It starts at the
	// lowest lane and slides down until no hole is left
	//
	//   lanes      a[1] a[3] a[2] a[2]
	//
	//   slot         6     7     8     9     10
	//   placed             a[1]  a[2]  a[3]
	//   filled       a[0]                           from another load
	//   first try          [--------------------]   nothing loads a[4]
	//   slide        [--------------------]         load a[0] to a[3], then shuffle 1 3 2 2
	B32 SlpPacker::findWindows(LoadFrame& frame) {
		U32 lowest = *std::min_element(frame.slots.begin(), frame.slots.end());
		U32 highest = *std::max_element(frame.slots.begin(), frame.slots.end());
		frame.start = lowest;
		frame.width = frame.laneCount;
		if(highest - lowest >= frame.laneCount) frame.width *= 2;
		if(frame.hasHole()) fillHoles(frame);
		while(frame.hasHole()) {
			if(!frame.start) return false;
			--frame.start;
		}
		return highest < frame.start + frame.width; // the slide may lose the highest lane
	}

	void SlpPacker::fillHoles(LoadFrame& frame) {
		Addr addr = frame.addr0;
		addr.offset -= frame.middle() * frame.laneBytes;
		for(U32 slot = 0; slot < frame.slotCount(); ++slot) {
			if(!frame.loads[slot]) frame.loads[slot] = memory->findLoad(frame.lane0, addr);
			addr.offset += frame.laneBytes;
		}
	}

	B32 SlpPacker::LoadFrame::place(LoadNode* load, const Addr& addr) {
		if(load->isVolatile() || load->getType() != lane0->getType()) return false;
		if(!detail::readSameState(load, lane0) || addr.group != addr0.group) return false;
		I64 distance = addr.offset - addr0.offset;
		if(distance % laneBytes != 0) return false;
		I64 slot = middle() + distance / laneBytes;
		if(slot < 0 || slot >= slotCount()) return false;
		loads[slot] = load;
		slots.push_back((U32)slot);
		return true;
	}

	B32 SlpPacker::LoadFrame::hasHole() const {
		Node* const* first = loads + start;
		return std::count(first, first + width, nullptr) != 0;
	}

	SlpPacker::Lanes SlpPacker::LoadFrame::window(U32 index) const {
		Lanes window;
		Node* const* first = loads + start + index * laneCount;
		window.assign(first, first + laneCount);
		return window;
	}

	B32 SlpPacker::LoadFrame::canShuffle() const {
		if(laneBytes < 4) return false; // no narrow shuffles, see shuffleDwords
		if(!hasTwoWindows()) return true;
		// One shufps takes the low half from the first window, the high half from the second
		if(laneBytes * laneCount != kVecBytes) return false;
		for(U32 i = 0; i < laneCount; ++i) {
			B32 isHighLane = i >= laneCount / 2;
			B32 readsSecond = slots[i] >= start + laneCount;
			if(isHighLane != readsSecond) return false;
		}
		return true;
	}

	Node* SlpPacker::vectorOp(const Lanes& lanes) {
		Node* lane0 = lanes[0];
		Opcode op = lane0->getOpcode();
		Opcode other = otherOpcode(lanes);
		B32 mixed = other != op;
		// A float blend raises the flags of both ops on every lane, addsubps does not
		if(mixed && lane0->getType()->isFloat() && !isAddSub(lanes)) return addSubShuffled(lanes);
		if(!opFits(lanes, other) || !takeBudget()) return nullptr;
		Operands inputs = vectorizeOperands(lanes, mixed);
		if(inputs.empty()) return nullptr;
		if(mixed) return blend(lanes, other, inputs);
		if(op == Opcode::Neg || op == Opcode::Not) return negOrNot(lanes, inputs[0]);
		Node* node = fn->make(op, vectorType(laneType(lane0), lanes.size()), inputs);
		return addVector(lanes, node, detail::opCost(node));
	}

	Opcode SlpPacker::otherOpcode(const Lanes& lanes) {
		Opcode op = lanes[0]->getOpcode();
		for(Node* lane : lanes)
			if(lane->getOpcode() != op) return lane->getOpcode();
		return op;
	}

	B32 SlpPacker::opFits(const Lanes& lanes, Opcode other) const {
		Node* lane0 = lanes[0];
		Opcode op = lane0->getOpcode();
		B32 isShift = isShiftOpcode(op);
		if(other != op) {
			if(!isBinaryOpcode(op) || !isBinaryOpcode(other)) return false;
			if(isShift || isShiftOpcode(other)) return false;
		}
		if(isShift && detail::shiftsPastWidth(lane0)) return false;
		B32 onlyAsMinMax = packsOnlyAsMinMax(lanes);
		for(Node* lane : lanes) {
			Opcode laneOp = lane->getOpcode();
			if(laneOp != op && laneOp != other) return false;
			if(!detail::hasRule(lane)) return false;
			// SSE shifts every lane by one amount
			if(isShift && lane->getInput(1) != lane0->getInput(1)) return false;
			if(onlyAsMinMax && !detail::feedsMinMax(lane)) return false;
		}
		return true;
	}

	// cmpltps signals on a quiet NaN, our ucomiss does not. We accept that only for a full vector
	B32 SlpPacker::packsOnlyAsMinMax(const Lanes& lanes) const {
		Opcode op = lanes[0]->getOpcode();
		if(op < Opcode::FLt || op > Opcode::FGe) return false;
		return lanes.size() * byteSize(lanes[0]->getInput(0)->getType()) < kVecBytes;
	}

	SlpPacker::Operands SlpPacker::vectorizeOperands(const Lanes& lanes, B32 mixed) {
		Node* lane0 = lanes[0];
		Opcode op = lane0->getOpcode();
		U32 vectorBytes = lanes.size() * byteSize(lane0->getType());
		Operands inputs;
		for(U32 k = 0; k < detail::packedInputCount(op); ++k) {
			Node* input = vectorize(operandLanes(lanes, k, mixed));
			if(!input) return {};
			inputs.push_back(input);
			// blendv needs a mask as wide as the lanes
			B32 isMask = op == Opcode::Select && k == 0;
			if(isMask && byteSize(input->getType()) != vectorBytes) return {};
		}
		if(isShiftOpcode(op)) inputs.push_back(lane0->getInput(1));
		return inputs;
	}

	SlpPacker::Lanes SlpPacker::operandLanes(const Lanes& lanes, U32 k, B32 mixed) {
		Lanes operands;
		for(Node* lane : lanes) {
			U32 side = k;
			if(!mixed && swapsSides(lane, lanes[0])) side = 1 - k;
			operands.push_back(lane->getInput(side));
		}
		return operands;
	}

	B32 SlpPacker::swapsSides(const Node* lane, const Node* lane0) {
		if(!lane->isCommutative()) return false;
		Node* left = lane0->getInput(0);
		return !alike(lane->getInput(0), left) && alike(lane->getInput(1), left);
	}

	B32 SlpPacker::alike(Node* a, Node* b) {
		if(a->getOpcode() != b->getOpcode()) return false;
		if(a == b || !isa<LoadNode>(a)) return true;
		U32 group = memory->addrOf(cast<LoadNode>(a)->getPointer()).group;
		return group == memory->addrOf(cast<LoadNode>(b)->getPointer()).group;
	}

	Node* SlpPacker::negOrNot(const Lanes& lanes, Node* operand) {
		B32 isNeg = lanes[0]->getOpcode() == Opcode::Neg;
		I64 value = -1;
		if(isNeg) value = 0;
		Type* type = operand->getType();
		Node* constant = fn->constInt(type->getVecElement(), value);
		Node* constants = fn->make(Opcode::Pack, type, List<Node*>(lanes.size(), constant));
		if(isNeg) return addVector(lanes, fn->binary(Opcode::Sub, constants, operand), 2);
		return addVector(lanes, fn->binary(Opcode::Xor, operand, constants), 2);
	}

	Node* SlpPacker::blend(const Lanes& lanes, Opcode other, const Operands& inputs) {
		Node* lane0 = lanes[0];
		Type* type = vectorType(lane0->getType(), lanes.size());
		Node* first = fn->make(lane0->getOpcode(), type, inputs);
		Node* second = fn->make(other, type, inputs);
		LaneIndices sources;
		for(Node* lane : lanes) {
			U32 source = sources.size();
			if(lane->getOpcode() == other) source += lanes.size();
			sources.push_back(source);
		}
		I32 cost = 3;
		if(isAddSub(lanes)) cost = 1; // lowers to one addsubps
		return addVector(lanes, shuffle(first, second, sources), cost);
	}

	Node* SlpPacker::addSubShuffled(const Lanes& lanes) {
		Lanes ordered = toAddSubOrder(lanes);
		if(ordered.size() < lanes.size()) return nullptr;
		if(!takeBudget()) return nullptr;
		// Not vectorize, a failed addsubps must not turn into a gather
		Node* addSub = vectorOp(ordered);
		if(!addSub) return nullptr;
		LaneIndices sources;
		for(Node* lane : lanes) {
			Node** place = std::find(ordered.begin(), ordered.end(), lane);
			sources.push_back((U32)(place - ordered.begin()));
		}
		return addVector(lanes, shuffle(addSub, addSub, sources), 1);
	}

	B32 SlpPacker::isAddSub(const Lanes& lanes) { return lanes == toAddSubOrder(lanes); }

	// sub, add, sub, add. Lanes without a partner are left out
	SlpPacker::Lanes SlpPacker::toAddSubOrder(const Lanes& lanes) {
		List<Node*> subs;
		List<Node*> adds;
		for(Node* lane : lanes) {
			if(lane->getOpcode() == Opcode::FSub) subs.push_back(lane);
			if(lane->getOpcode() == Opcode::FAdd) adds.push_back(lane);
		}
		Lanes ordered;
		for(U32 i = 0; i < std::min(subs.size(), adds.size()); ++i) {
			ordered.push_back(subs[i]);
			ordered.push_back(adds[i]);
		}
		return ordered;
	}

	// trunc(op(ext a, ext b)) is op(a, b) on narrow lanes, see isNarrowable
	Node* SlpPacker::demote(const Lanes& lanes) {
		Node* lane0 = lanes[0];
		if(lane0->getOpcode() != Opcode::Trunc) return nullptr;
		if(!(detail::typeBits(lane0->getType()) & detail::kNarrow)) return nullptr;
		Node* wide0 = lane0->getInput(0);
		for(Node* lane : lanes)
			if(!detail::isDemotable(lane, wide0)) return nullptr;
		if(!takeBudget()) return nullptr;
		Operands inputs = vectorizeNarrowed(lanes);
		if(inputs.empty()) return nullptr;
		Type* type = vectorType(lane0->getType(), lanes.size());
		Node* node = fn->make(detail::narrowOpcode(wide0), type, inputs);
		return addVector(lanes, node, detail::opCost(node));
	}

	SlpPacker::Operands SlpPacker::vectorizeNarrowed(const Lanes& lanes) {
		Node* wide0 = lanes[0]->getInput(0);
		Opcode op = wide0->getOpcode();
		Operands inputs;
		for(U32 k = 0; k < detail::packedInputCount(op); ++k) {
			Lanes operands;
			for(Node* lane : lanes) {
				Node* wide = lane->getInput(0);
				operands.push_back(narrowOperand(wide->getInput(k), lane->getType()));
			}
			if(std::count(operands.begin(), operands.end(), nullptr)) return {};
			Node* input = vectorize(operands);
			if(!input) return {};
			inputs.push_back(input);
		}
		if(isShiftOpcode(op)) inputs.push_back(wide0->getInput(1));
		return inputs;
	}

	Node* SlpPacker::narrowOperand(Node* wide, Type* narrowType) {
		if(const ConstantNode* constant = dyn_cast<ConstantNode>(wide)) {
			I64 value = signExtend(constant->getValue(), narrowType->getIntWidth());
			return fn->constInt(narrowType, value);
		}
		if(!isExtendOpcode(wide->getOpcode())) return nullptr;
		if(wide->getInput(0)->getType() != narrowType) return nullptr;
		return wide->getInput(0);
	}

	Node* SlpPacker::gather(const Lanes& lanes) {
		Node* lane0 = lanes[0];
		detail::TypeSet laneBits = detail::typeBits(lane0->getType());
		if(!laneBits) return nullptr;
		I32 variables = 0;
		for(Node* lane : lanes)
			if(!isa<ConstantNode>(lane)) ++variables;
		// No narrow inserts, see insertLane
		if(variables && (laneBits & detail::kNarrow)) return nullptr;
		Type* type = vectorType(lane0->getType(), lanes.size());
		if(variables && lanes.allSame())
			return addVector(lanes, fn->make(Opcode::Splat, type, {lane0}), 1);
		I32 cost = variables + detail::needsPoolLoad(lanes);
		return addVector(lanes, fn->make(Opcode::Pack, type, lanes), cost);
	}
} // namespace rat
