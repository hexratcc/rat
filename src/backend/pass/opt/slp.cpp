#include "pass/opt/slp.h"

#include "ir/function.h"
#include "ir/node.h"
#include "ir/type.h"
#include "pass/opt/load_canon.h"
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

	// Store windows chain by chain, then reductions. Returns the number of packs
	U32 SlpPass::runOnFunction(Function& function, const TargetInfo& target) {
		fn = &function;
		ptrBytes = target.getPointerSizeInBytes();
		LoadCanonPass::Handoff handoff = LoadCanonPass::takeHandoff(function);
		memory = SlpMemory(std::move(handoff.addrs), ptrBytes);
		for(const List<StoreNode*>& chain : handoff.chains)
			for(StoreNode* store : chain) memory.noteChainStore(store);
		U32 packsBefore = packedWindows + packedReductions;
		movedChains.clear();
		if(!handoff.hoists.empty()) movedChains = std::move(handoff.movedChains);
		keepsHoists.assign(handoff.chains.size(), false);
		for(U32 c = 0; c < handoff.chains.size(); ++c)
			if(packChain(handoff.chains[c])) keepsHoists[c] = true;
		// Other chains get their loads back, hoisted loads would sit far from their use
		LoadCanonPass::unhoistLoads(handoff.hoists, keepsHoists);
		memory.forgetLoads(); // unhoisted loads changed their state
		function.eliminateDeadNodes();
		// Walk a copy, packing adds nodes
		for(Node* node : List<Node*>(function.begin(), function.end())) packReduction(node);
		// Drop replaced scalars and rejected vectors
		function.eliminateDeadNodes();
		return packedWindows + packedReductions - packsBefore;
	}

	// A stretch is a run of disjoint stores nothing reads in between, so they can reorder.
	// True if any window packed
	B32 SlpPass::packChain(const List<StoreNode*>& chain) {
		U32 windowsBefore = packedWindows;
		List<StoreAccess> stretch;
		for(StoreNode* store : chain) {
			StoreAccess next = memory.accessOf(store);
			B32 prevUnread = stretch.empty() || stretch.back().store->getUsers().size() == 1;
			B32 joins = prevUnread && stretch.size() < kMaxStretch;
			for(const StoreAccess& member : stretch)
				joins = joins && disjoint(next.addr, next.size, member.addr, member.size);
			if(!joins) packStretch(stretch);
			stretch.push_back(next);
		}
		packStretch(stretch);
		return packedWindows != windowsBefore;
	}

	// Packs windows in address order and empties the stretch
	void SlpPass::packStretch(List<StoreAccess>& stretch) {
		vectors.clear(); // packs of one stretch share vectors
		std::sort(stretch.begin(), stretch.end(), byAddress);
		for(U32 start = 0; start < stretch.size();) {
			const StoreAccess& first = stretch[start];
			B32 scalar = detail::typeBits(first.store->getValue()->getType()) != 0;
			U32 maxCount = scalar ? kVecBytes / first.size : 1;
			U32 count = 1;
			for(; count < maxCount && start + count < stretch.size(); ++count) {
				const Addr& addr = stretch[start + count].addr;
				if(addr.group != first.addr.group || addr.offset != first.addr.offset + count * first.size)
					break;
			}
			// Round down, lane counts are powers of two
			count = 1u << (63 - countLeadingZeros64(count));
			while(count > 1 && !packWindow(stretch.data() + start, count))
				count /= 2; // retry with the first half
			start += count;
		}
		stretch.clear();
	}

	B32 SlpPass::byAddress(const StoreAccess& a, const StoreAccess& b) {
		return std::pair(a.addr.group, a.addr.offset) < std::pair(b.addr.group, b.addr.offset);
	}

	// Merge the window into one vector store
	B32 SlpPass::packWindow(const StoreAccess* window, U32 count) {
		Lanes values;
		Set<const Node*> stores;
		for(U32 i = 0; i < count; ++i) {
			values.push_back(window[i].store->getValue());
			stores.insert(window[i].store);
		}
		I32 gain = (I32)count - 1; // stores saved
		List<Node*> roots = tryPack({values}, std::move(stores), gain, kMinProfit);
		if(roots.empty()) return false;
		window[0].store->setInput(detail::kValueInput, roots[0]);
		for(U32 i = 1; i < count; ++i) {
			StoreNode* store = window[i].store;
			store->replaceAllUsesWith(store->getMemory());
			store->clearInputs(); // a store with no control is dead
		}
		if(!movedChains.empty()) keepLaneHoists();
		++packedWindows;
		return true;
	}

	void SlpPass::keepLaneHoists() {
		for(U32 i = packStart; i < vectors.size(); ++i) {
			if(!isa<LoadNode>(vectors[i].node) && !isa<SplatNode>(vectors[i].node)) continue;
			for(Node* lane : vectors[i].lanes)
				if(lane->getId() < movedChains.size() && movedChains[lane->getId()])
					keepsHoists[movedChains[lane->getId()] - 1] = true;
		}
	}

	// Pack the chain that ends at root, then fold the lanes
	void SlpPass::packReduction(Node* root) {
		// min and max reassociate too
		B32 minMax = detail::isMinMax(root) && detail::hasRule(root->getInput(0));
		B32 reassociates = root->isCommutative() || minMax;
		// Roots are i32, i64, f32 or f64, so i1 compares drop out. fsub and fdiv do not commute,
		// folding them would raise flags the scalar code does not, fsub under directed rounding
		U8 bits = detail::typeBits(root->getType()) & (detail::kInt32Int64 | detail::kFloat);
		B32 floatRoot = bits & detail::kFloat;
		// Only a live last step is a root
		if(!reassociates || !bits || !detail::hasRule(root) || !root->hasUsers()) return;
		for(Node* user : root->getUsers())
			if(detail::isSameStep(user, root)) return;
		Terms steps = {root};													 // die with the pack
		if(minMax) steps.push_back(root->getInput(0)); // the compare dies with its select
		// A float root packs just its two operands, lane 0 op lane 1 is the scalar op exactly.
		// A 2-lane f32 repeats in the upper lanes, so no extra flags, see repeatsLanes
		U32 firstInput = minMax ? 1 : 0; // input 0 of a select is its condition
		Terms terms = {root->getInput(firstInput), root->getInput(firstInput + 1)};
		if(!floatRoot)
			terms = flatten(root, steps); // an int root packs its whole chain
		else if(terms[0]->getOpcode() != terms[1]->getOpcode() || !detail::hasRule(terms[0]))
			return; // both terms must be the same packable op
		U32 laneCount = floatRoot ? 2 : kVecBytes / root->getType()->byteSize(ptrBytes);
		U32 vectorCount = terms.size() / laneCount;
		// Most roots stop here, before we allocate
		if(!vectorCount) return;
		List<Lanes> tuples(vectorCount);
		for(U32 i = 0; i < vectorCount * laneCount; ++i) tuples[i / laneCount].push_back(terms[i]);
		// Scalar steps saved minus vector ops, a shuffle and op per fold round, and the extract
		I32 gain = (I32)(vectorCount * (laneCount - 1)) - 2 * (I32)(laneCount / 2) - 1;
		vectors.clear();
		Set<const Node*> dead(steps.begin(), steps.end());
		List<Node*> termVectors = tryPack(tuples, std::move(dead), gain, kMinReduceProfit);
		if(termVectors.empty()) return;
		// Vectors spill around a call, then only an int reduction saving kMinProfit pays
		B32 paysAcrossCall = !floatRoot && gain >= kMinProfit;
		if(!paysAcrossCall && loadsBeforeCall()) {
			rollback(packStart);
			return;
		}
		root->replaceAllUsesWith(foldLanes(root, termVectors, terms));
		++packedReductions;
	}

	// Terms of the chain in source order. Inner steps and their compares go to steps
	SlpPass::Terms SlpPass::flatten(Node* root, Terms& steps) {
		B32 minMax = isa<SelectNode>(root);
		// An inner step feeds only the next step, a min or max step also the next compare.
		// Counting users is enough, a compare takes the arms of its select, see isMinMax
		U32 stepUsers = minMax ? 2 : 1;
		// min and max chains run through the false arm, it counts as the left operand
		U32 leftInput = minMax ? 2 : 0;
		Terms terms;
		Terms todo = {root->getInput(leftInput), root->getInput(1)};
		while(!todo.empty()) {
			Node* node = todo.back();
			todo.pop_back();
			B32 isStep = detail::isSameStep(node, root) && node->getUsers().size() == stepUsers;
			B32 room = terms.size() + todo.size() + 2 <= kMaxTerms; // a step adds two terms
			if(isStep && room) {
				steps.push_back(node);
				if(minMax) steps.push_back(node->getInput(0)); // its compare dies with it
				todo.push_back(node->getInput(leftInput));
				todo.push_back(node->getInput(1));
			} else
				terms.push_back(node);
		}
		std::reverse(terms.begin(), terms.end());
		return terms;
	}

	// A compare lane is a mask as wide as its operands
	Type* SlpPass::laneType(const Node* lane) const {
		if(!isCompareOpcode(lane->getOpcode())) return lane->getType();
		return fn->types().getInt(8 * byteSize(lane->getInput(0)->getType()));
	}

	// The sources count through the lanes of first, then of second
	Node* SlpPass::shuffle(Node* first, Node* second, const LaneIndices& sources) {
		assert(sources.size() <= ShuffleNode::kMaxLanes);
		U16 selector = 0;
		for(U32 i = 0; i < sources.size(); ++i)
			selector |= (U16)(sources[i] << (ShuffleNode::kSourceBits * i));
		return fn->make(Opcode::Shuffle, first->getType(), {first, second}, selector);
	}

	// Combine the vectors, fold them into lane 0, then combine in the leftover scalar terms
	Node* SlpPass::foldLanes(Node* root, const List<Node*>& termVectors, const Terms& terms) {
		Node* folded = termVectors[0];
		for(U32 i = 1; i < termVectors.size(); ++i) folded = combine(root, folded, termVectors[i]);
		U32 laneCount = folded->getType()->getVecLanes();
		// Each round combines lane i with lane i ^ half, lane 0 ends up with all of them
		for(U32 half = laneCount / 2; half; half /= 2) {
			U16 sel = 0; // nibble i is the source of lane i
			for(U32 i = 0; i < laneCount; ++i) sel |= (U16)((i ^ half) << (ShuffleNode::kSourceBits * i));
			Node* shuffle = fn->make(Opcode::Shuffle, folded->getType(), {folded, folded}, sel);
			folded = combine(root, folded, shuffle);
		}
		Node* result = fn->make(Opcode::Extract, root->getType(), {folded}, 0);
		for(U32 i = (U32)termVectors.size() * laneCount; i < terms.size(); ++i)
			result = combine(root, result, terms[i]);
		return result;
	}

	// a op b like root, a compare and select for min and max
	Node* SlpPass::combine(Node* root, Node* a, Node* b) {
		if(!isa<SelectNode>(root)) return fn->binary(root->getOpcode(), a, b);
		Node* compare = root->getInput(0);
		Type* type = a->getType();
		Type* maskType = compare->getType();
		if(type->isVec()) maskType = fn->types().getVec(laneType(compare), type->getVecLanes());
		Node* inputs[2] = {a, b};
		if(!picksCompareLhs(root)) std::swap(inputs[0], inputs[1]);
		Node* mask = fn->make(compare->getOpcode(), maskType, NodeSpan(inputs, 2));
		return fn->make(Opcode::Select, type, {mask, a, b});
	}

	// A call follows a wide load of the pack. The fold may land after it, and SysV saves no xmm
	// register, so the vectors spill
	B32 SlpPass::loadsBeforeCall() {
		List<Node*> states;
		for(const Vector& vec : vectors)
			if(LoadNode* load = dyn_cast<LoadNode>(vec.node)) detail::addOnce(states, load->getMemory());
		return memory.callFollows(std::move(states));
	}

	// One vector per tuple, empty if a tuple fails or gain stays below minProfit. gain comes in
	// as the ops saved outside the vectors and leaves as the pack total
	List<Node*>
	SlpPass::tryPack(const List<Lanes>& tuples, Set<const Node*> dead, I32& gain, I32 minProfit) {
		packStart = (U32)vectors.size();
		budget = kMaxOps * (U32)tuples.size();
		List<Node*> roots;
		for(const Lanes& tuple : tuples) roots.push_back(vectorize(tuple));
		// Newest first, so users die before their operands
		for(U32 i = (U32)vectors.size(); i-- > packStart;) {
			for(Node* lane : vectors[i].lanes) gain += markDead(lane, dead);
			gain -= vectors[i].cost;
		}
		if(gain >= minProfit && !std::count(roots.begin(), roots.end(), nullptr)) return roots;
		rollback(packStart);
		return {};
	}

	// lane dies when every user dies, or it is a load and the user stores it
	B32 SlpPass::markDead(Node* lane, Set<const Node*>& dead) {
		if(lane->getUsers().size() > kMaxUsers) return false;
		for(U32 i = 0; i < lane->getUsers().size(); ++i) {
			Node* user = lane->getUsers()[i];
			B32 storesIt = isa<StoreNode>(user) && lane->getUserSlot(i) == detail::kValueInput;
			if(!dead.count(user) && !(isa<LoadNode>(lane) && storesIt)) return false;
		}
		return dead.insert(lane).second; // counted once
	}

	Node* SlpPass::vectorize(const Lanes& lanes) {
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

	Node* SlpPass::findVector(const Lanes& lanes) {
		for(U32 i = (U32)vectors.size(); i-- > 0;) {
			const Vector& known = vectors[i];
			if(!(known.lanes == lanes)) continue;
			if(i >= packStart) return known.node;
			return addVector(lanes, known.node, 0); // free, but its lanes die for this pack too
		}
		return nullptr;
	}

	Node* SlpPass::addVector(const Lanes& lanes, Node* node, I32 cost) {
		vectors.push_back({lanes, node, cost});
		return node;
	}

	// Nodes with a cost are ours, without inputs they die
	void SlpPass::rollback(U32 keep) {
		while(vectors.size() > keep) {
			if(vectors.back().cost) vectors.back().node->clearInputs();
			vectors.pop_back();
		}
	}

	B32 SlpPass::takeBudget() {
		if(!budget) return false;
		--budget;
		return true;
	}

	Node* SlpPass::wideLoad(const Lanes& lanes) {
		if(!isa<LoadNode>(lanes[0])) return nullptr;
		LoadFrame frame;
		if(!placeLanes(lanes, frame)) return nullptr;
		if(frame.slots.allSame()) return splatLoad(lanes);
		if(!findWindows(frame)) return nullptr;
		B32 inOrder = lanes == frame.window(0);
		if(!inOrder && !frame.canShuffle()) return nullptr;
		if(memory.forwardStalls(frame.first(), frame.byteSize())) return nullptr;
		Node* low = windowLoad(frame.window(0));
		if(inOrder) return low;
		Node* high = low;
		if(frame.hasTwoWindows()) high = windowLoad(frame.window(1));
		LaneIndices sources;
		for(U32 slot : frame.slots) sources.push_back(slot - frame.start);
		return addVector(lanes, shuffle(low, high, sources), 1);
	}

	Node* SlpPass::splatLoad(const Lanes& lanes) {
		LoadNode* lane0 = cast<LoadNode>(lanes[0]);
		Type* type = lane0->getType();
		if(byteSize(type) < 4) return nullptr; // no narrow splats, see emitVSplat
		// A new load, so the scheduler can put it next to its use
		LoadNode* load = loadLike(lane0, type);
		memory.indexLoad(load); // it may fill a hole when the lanes are dead
		Node* splat = fn->make(Opcode::Splat, vectorType(type, lanes.size()), {load});
		return addVector(lanes, splat, 1);
	}

	Node* SlpPass::windowLoad(const Lanes& window) {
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

	LoadNode* SlpPass::loadLike(LoadNode* load, Type* type) {
		Operands inputs = {load->getControl(), load->getMemory(), load->getPointer()};
		return cast<LoadNode>(fn->make(Opcode::Load, type, inputs));
	}

	B32 SlpPass::placeLanes(const Lanes& lanes, LoadFrame& frame) {
		frame.lane0 = cast<LoadNode>(lanes[0]);
		frame.addr0 = memory.addrOf(frame.lane0->getPointer());
		frame.laneBytes = byteSize(frame.lane0->getType());
		frame.laneCount = lanes.size();
		for(Node* lane : lanes) {
			LoadNode* load = dyn_cast<LoadNode>(lane);
			if(!load) return false;
			// Look up even a load we reject, a later reduction may replace part of its address
			Addr addr = memory.addrOf(load->getPointer());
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
	B32 SlpPass::findWindows(LoadFrame& frame) {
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

	void SlpPass::fillHoles(LoadFrame& frame) {
		Addr addr = frame.addr0;
		addr.offset -= frame.middle() * frame.laneBytes;
		for(U32 slot = 0; slot < frame.slotCount(); ++slot) {
			if(!frame.loads[slot]) frame.loads[slot] = memory.findLoad(frame.lane0, addr);
			addr.offset += frame.laneBytes;
		}
	}

	B32 SlpPass::LoadFrame::place(LoadNode* load, const Addr& addr) {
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

	B32 SlpPass::LoadFrame::hasHole() const {
		Node* const* first = loads + start;
		return std::count(first, first + width, nullptr) != 0;
	}

	SlpPass::Lanes SlpPass::LoadFrame::window(U32 index) const {
		Lanes window;
		Node* const* first = loads + start + index * laneCount;
		window.assign(first, first + laneCount);
		return window;
	}

	B32 SlpPass::LoadFrame::canShuffle() const {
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

	Node* SlpPass::vectorOp(const Lanes& lanes) {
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

	Opcode SlpPass::otherOpcode(const Lanes& lanes) {
		Opcode op = lanes[0]->getOpcode();
		for(Node* lane : lanes)
			if(lane->getOpcode() != op) return lane->getOpcode();
		return op;
	}

	B32 SlpPass::opFits(const Lanes& lanes, Opcode other) const {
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
	B32 SlpPass::packsOnlyAsMinMax(const Lanes& lanes) const {
		Opcode op = lanes[0]->getOpcode();
		if(op < Opcode::FLt || op > Opcode::FGe) return false;
		return lanes.size() * byteSize(lanes[0]->getInput(0)->getType()) < kVecBytes;
	}

	SlpPass::Operands SlpPass::vectorizeOperands(const Lanes& lanes, B32 mixed) {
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

	SlpPass::Lanes SlpPass::operandLanes(const Lanes& lanes, U32 k, B32 mixed) {
		Lanes operands;
		for(Node* lane : lanes) {
			U32 side = k;
			if(!mixed && swapsSides(lane, lanes[0])) side = 1 - k;
			operands.push_back(lane->getInput(side));
		}
		return operands;
	}

	B32 SlpPass::swapsSides(const Node* lane, const Node* lane0) {
		if(!lane->isCommutative()) return false;
		Node* left = lane0->getInput(0);
		return !alike(lane->getInput(0), left) && alike(lane->getInput(1), left);
	}

	B32 SlpPass::alike(Node* a, Node* b) {
		if(a->getOpcode() != b->getOpcode()) return false;
		if(a == b || !isa<LoadNode>(a)) return true;
		U32 group = memory.addrOf(cast<LoadNode>(a)->getPointer()).group;
		return group == memory.addrOf(cast<LoadNode>(b)->getPointer()).group;
	}

	Node* SlpPass::negOrNot(const Lanes& lanes, Node* operand) {
		B32 isNeg = lanes[0]->getOpcode() == Opcode::Neg;
		I64 value = -1;
		if(isNeg) value = 0;
		Type* type = operand->getType();
		Node* constant = fn->constInt(type->getVecElement(), value);
		Node* constants = fn->make(Opcode::Pack, type, List<Node*>(lanes.size(), constant));
		if(isNeg) return addVector(lanes, fn->binary(Opcode::Sub, constants, operand), 2);
		return addVector(lanes, fn->binary(Opcode::Xor, operand, constants), 2);
	}

	Node* SlpPass::blend(const Lanes& lanes, Opcode other, const Operands& inputs) {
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

	Node* SlpPass::addSubShuffled(const Lanes& lanes) {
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

	B32 SlpPass::isAddSub(const Lanes& lanes) { return lanes == toAddSubOrder(lanes); }

	// sub, add, sub, add. Lanes without a partner are left out
	SlpPass::Lanes SlpPass::toAddSubOrder(const Lanes& lanes) {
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
	Node* SlpPass::demote(const Lanes& lanes) {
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

	SlpPass::Operands SlpPass::vectorizeNarrowed(const Lanes& lanes) {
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

	Node* SlpPass::narrowOperand(Node* wide, Type* narrowType) {
		if(const ConstantNode* constant = dyn_cast<ConstantNode>(wide)) {
			I64 value = signExtend(constant->getValue(), narrowType->getIntWidth());
			return fn->constInt(narrowType, value);
		}
		if(!isExtendOpcode(wide->getOpcode())) return nullptr;
		if(wide->getInput(0)->getType() != narrowType) return nullptr;
		return wide->getInput(0);
	}

	Node* SlpPass::gather(const Lanes& lanes) {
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
