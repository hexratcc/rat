#include "emit/emit.h"

namespace rat::cc {
	namespace detail {
		U32 alignedChunkWidth(U32 offset, U32 size) {
			constexpr U32 kMaxChunkBytes = 8;
			U32 w = kMaxChunkBytes;
			while(w > 1 && (offset % w != 0 || offset + w > size)) w >>= 1;
			return w;
		}
	} // namespace detail

	Emitter::Emitter(Module& module, const TargetLayout& layout, B32 localsInMemory)
	: mod(module),
		lay(layout),
		localsInMemory(localsInMemory) {}

	// whole eightbytes, so register halves of an aggregate can be stored and loaded
	Node* Emitter::allocBytes(Function& fn, U32 size, U32 align) {
		size = (U32)alignUp(size, 8);
		return allocAligned(fn, byteArrayType(size), size, align);
	}

	Node* Emitter::declSlot(Function& fn, const Declarator& d, Type* ty, U32 size) {
		return allocAligned(fn, ty, size, declAlign(d));
	}

	// the frame is aligned to 16, above that we round up inside a larger slot
	Node* Emitter::allocAligned(Function& fn, Type* ty, U32 size, U32 align) {
		if(align <= 16) return fn.alloc(ty, align);
		return alignPtr(fn, fn.alloc(byteArrayType(size + align - 16), 16), align);
	}

	Node* Emitter::alignPtr(Function& fn, Node* ptr, U32 align) {
		return fn.and_(fn.add(ptr, constSize(fn, align - 1)), constSize(fn, -(I64)align));
	}

	Node* Emitter::emitArrayByteSize(Function& fn, CType t) {
		Node* count = constSize(fn, 1);
		CType cur = t;
		while(isArrayType(cur)) {
			Node* dim = vlaDimCount(fn, cur);
			if(!dim) return nullptr;
			count = fn.mul(count, dim);
			cur = cur.array->elem;
		}
		return fn.mul(count, constSize(fn, byteSize(cur)));
	}

	// the outer bound of arr as a node
	Node* Emitter::vlaDimCount(Function& fn, CType arr) {
		if(arr.array->count != 0 || !arr.array->countExpr) return constSize(fn, arr.array->count);
		auto bound = func.vlaDims.find(arr.array);
		if(bound != func.vlaDims.end()) return fn.get(bound->second);
		Value v = emitExpr(fn, arr.array->countExpr);
		if(!v.node) return nullptr;
		Function::Var dimVar = fn.newVar("vla.dim", irType(sizeType(lay)));
		func.vlaDims[arr.array] = dimVar;
		fn.set(dimVar, convert(fn, v.node, v.type, sizeType(lay)));
		return fn.get(dimVar);
	}

	// takes every bound of t the parser left open, also behind pointers, inner first
	// a constant is folded into the type, any other is evaluated once for all later uses
	B32 Emitter::bindVlaDims(Function* fn, CType t) {
		if(!t.array) return true;
		if(!bindVlaDims(fn, t.array->elem)) return false;
		ArrayType* dim = const_cast<ArrayType*>(t.array);
		if(dim->count != 0 || !dim->countExpr) return true;
		I64 count;
		if(folder.evalInt(dim->countExpr, count)) {
			if(count > 0) {
				dim->count = (U64)count;
				dim->countExpr = nullptr;
			}
			return true;
		}
		if(!fn) return failArrayCount();
		return vlaDimCount(*fn, t) != nullptr;
	}

	// arr with count as its outer bound, set in place so expressions the parser typed see it
	// an unsized array of a declarator is its own, see declareObject
	CType Emitter::completeArray(CType arr, U64 count) {
		ArrayType* dim = const_cast<ArrayType*>(arr.array);
		dim->count = count;
		dim->countExpr = nullptr;
		return arr;
	}

	// the outer bound of arr, false when it is not a constant
	B32 Emitter::arrayBound(CType arr, I64& count) {
		count = (I64)arr.array->count;
		return !arr.array->countExpr || folder.evalInt(arr.array->countExpr, count);
	}

	// length of an array compound literal, false when it is not a positive constant
	B32 Emitter::compoundArrayCount(const Expr* e, I64& count) {
		CType ty = e->compound.type;
		count = 0;
		if(!isUnsizedArray(ty)) return arrayBound(ty, count) && count > 0;
		count = (I64)initArrayCount(arrayElem(ty), e->compound.init);
		return count > 0;
	}

	Type* Emitter::irType(CType t) {
		if(t.ptr > 0 || isArrayType(t) || isAggregate(t)) return mod.getPtr();
		if(isFloating(t)) return mod.getFloat(t.bits);
		return mod.getInt(t.bits == 0 ? 32 : t.bits);
	}

	CType Emitter::funcPtrType(const FunctionSignature& sig) {
		CType t;
		t.func = sig.type;
		t.ptr = 1;
		return t;
	}

	Node* Emitter::convert(Function& fn, Node* n, CType from, CType to) {
		if(isComplexType(to)) return toComplex(fn, {n, from}, to).node;
		if(isComplexType(from)) return convert(fn, complexReal(fn, {n, from}), complexElem(from), to);
		if(isPointer(to) && !isPointer(from) && !isFloating(from)) {
			U32 fromBits = from.bits == 0 ? 32 : from.bits;
			B32 zeroExtend = fromBits < lay.ptrBytes * 8 && from.isUnsigned();
			if(ConstantNode* c = dyn_cast<ConstantNode>(n)) {
				I64 value = c->getValue();
				if(zeroExtend) value &= ((I64)1 << fromBits) - 1;
				return fn.constInt(mod.getPtr(), value);
			}
			Opcode ext = zeroExtend ? Opcode::ZExt : Opcode::SExt;
			return fn.convert(ext, n, mod.getPtr());
		}
		if(isPointer(from) && isInteger(to))
			from.bits = lay.ptrBytes * 8; // then truncates or tests like an integer of pointer width
		else if(isPointer(from) || isPointer(to))
			return n;
		B32 fromF = isFloating(from), toF = isFloating(to);
		if(fromF || toF) {
			if(to.isVoid()) return n;
			if(fromF && toF) { // float <-> float
				if(from.bits == to.bits) return n;
				return fn.convert(to.bits > from.bits ? Opcode::FPExt : Opcode::FPTrunc, n, irType(to));
			}
			if(fromF) { // float -> integer
				if(to.bits == 1) return fn.compare(Opcode::FNe, n, fn.constFloat(irType(from), 0.0));
				return fn.convert(to.isUnsigned() ? Opcode::FPToUI : Opcode::FPToSI, n, irType(to));
			}
			// integer -> float
			return fn.convert(from.isUnsigned() ? Opcode::UIToFP : Opcode::SIToFP, n, irType(to));
		}
		if(to.isVoid()) return n;
		if(to.bits == 1) return fn.ne(n, fn.constInt(irType(from), 0));
		Node* r = n;
		if(from.bits != to.bits) {
			Opcode resize = Opcode::SExt;
			if(to.bits < from.bits)
				resize = Opcode::Trunc;
			else if(from.isUnsigned())
				resize = Opcode::ZExt;
			r = fn.convert(resize, n, irType(to));
		}
		return reduceBitfield(fn, r, to);
	}

	Node* Emitter::reduceBitfield(Function& fn, Node* n, CType t) {
		if(t.bitPrec == 0 || t.bitPrec >= t.bits || !isInteger(t)) return n;
		Type* ty = irType(t);
		if(t.isUnsigned()) return fn.and_(n, fn.constInt(ty, (I64)((1ull << t.bitPrec) - 1)));
		U32 lo = t.bits - t.bitPrec;
		return fn.ashr(fn.shl(n, fn.constInt(ty, lo)), fn.constInt(ty, lo));
	}

	Node* Emitter::toBool(Function& fn, const Value& v) {
		if(isComplexType(v.type)) {
			CType re = complexElem(v.type);
			Node* zero = fn.constFloat(irType(re), 0.0);
			Node* rNz = fn.compare(Opcode::FNe, complexReal(fn, v), zero);
			Node* iNz = fn.compare(Opcode::FNe, complexImag(fn, v), zero);
			return fn.or_(rNz, iNz);
		}
		if(isFloating(v.type))
			return fn.compare(Opcode::FNe, v.node, fn.constFloat(irType(v.type), 0.0));
		return fn.ne(v.node, fn.constInt(irType(v.type), 0));
	}

	B32 Emitter::emitMemberLValue(Function& fn, const Expr* e, LValue& out) {
		Node* baseAddr;
		if(e->member.arrow) {
			Value p = emitExpr(fn, e->member.base);
			if(!p.node) return false;
			baseAddr = p.node;
		} else {
			LValue base;
			if(!emitLValue(fn, e->member.base, base)) return false;
			baseAddr = base.addr;
		}
		CType structType;
		const Field* f = nullptr;
		memberField(e, structType, f); // the parser found it, see memberType
		out.addr = offsetPtr(fn, baseAddr, f->offset);
		out.type = e->type;
		out.isBitfield = f->isBitfield();
		out.bitWidth = f->bitWidth;
		out.bitOffset = f->bitOffset;
		return true;
	}

	B32 Emitter::emitCompoundLitLValue(Function& fn, const Expr* e, LValue& out) {
		Value v = emitExpr(fn, e);
		if(!v.node) return false;
		out.type = e->compound.type;
		if(isArrayType(out.type) || isStruct(out.type)) {
			out.addr = v.node;
		} else {
			Node* slot = fn.alloc(irType(v.type));
			fn.store(slot, v.node);
			out.addr = slot;
		}
		return true;
	}

	B32 Emitter::emitLValue(Function& fn, const Expr* e, LValue& out) {
		diag.offset = e->offset;
		if(e->kind == ExprKind::Ident) {
			const String& name = *e->ident.name;
			Symbol sym = lookupSymbol(name);
			if(sym.kind == Symbol::Kind::None || sym.kind == Symbol::Kind::Function)
				return failUndeclared(name);
			out.type = sym.type;
			if(sym.local && !sym.local->inMem()) {
				out.kind = LValue::Kind::Var;
				out.var = sym.local->var;
				return true;
			}
			out.addr = sym.local ? sym.local->addr : fn.global(syms.resolveAlias(name));
			return true;
		}
		if(e->kind == ExprKind::Unary && e->unary.op == ExprOp::Deref) {
			Value p = emitExpr(fn, e->unary.operand);
			if(!p.node) return false;
			out.addr = p.node;
			out.type = pointee(p.type);
			return true;
		}
		if(e->kind == ExprKind::Unary && (e->unary.op == ExprOp::Real || e->unary.op == ExprOp::Imag)) {
			LValue base;
			if(!emitLValue(fn, e->unary.operand, base)) return false;
			if(!isComplexType(base.type) || base.isVar())
				return diag.fail("'__real__'/'__imag__' require a complex lvalue");
			CType re = complexElem(base.type);
			out.addr = base.addr;
			if(e->unary.op == ExprOp::Imag) out.addr = offsetPtr(fn, base.addr, byteSize(re));
			out.type = re;
			return true;
		}
		if(e->kind == ExprKind::Member) return emitMemberLValue(fn, e, out);
		if(e->kind == ExprKind::CompoundLit) return emitCompoundLitLValue(fn, e, out);
		if(e->kind == ExprKind::StrLit) {
			out.addr = fn.global(internString(e));
			out.type = e->type;
			return true;
		}
		CType st = valueType(e->type);
		if(isStruct(st)) {
			Value v = emitExpr(fn, e);
			if(!v.node) return false;
			out.addr = v.node;
			out.type = st;
			return true;
		}
		return diag.fail("expression is not assignable");
	}

	Node* Emitter::loadLValue(Function& fn, const LValue& lv) {
		if(lv.isVar()) return fn.get(lv.var);
		B32 isVolatile = isTopVolatile(lv.type);
		if(lv.isBitfield) {
			U32 unitBits = byteSize(lv.type) * 8;
			Type* ty = mod.getInt(unitBits);
			Node* unit = fn.load(ty, lv.addr, isVolatile);
			U32 hi = unitBits - lv.bitOffset - lv.bitWidth;
			U32 lo = unitBits - lv.bitWidth;
			Node* n = unit;
			if(hi) n = fn.shl(n, fn.constInt(ty, hi));
			Opcode shiftDown = lv.type.isUnsigned() ? Opcode::LShr : Opcode::AShr;
			if(lo) n = fn.binary(shiftDown, n, fn.constInt(ty, lo));
			Type* want = irType(lv.type);
			if(want == ty) return n;
			return fn.convert(Opcode::Trunc, n, want);
		}
		return fn.load(irType(lv.type), lv.addr, isVolatile);
	}

	void Emitter::storeLValue(Function& fn, const LValue& lv, Node* value) {
		if(lv.isVar()) {
			fn.set(lv.var, value);
			dropRestrictParam(fn, lv.var);
			return;
		}
		B32 isVolatile = isTopVolatile(lv.type);
		if(lv.isBitfield) {
			U32 unitBits = byteSize(lv.type) * 8;
			Type* ty = mod.getInt(unitBits);
			U64 maskBits = lv.bitWidth >= 64 ? ~0ull : ((1ull << lv.bitWidth) - 1);
			U64 shifted = maskBits << lv.bitOffset;
			Node* unit = fn.load(ty, lv.addr, isVolatile);
			Node* cleared = fn.and_(unit, fn.constInt(ty, (I64)~shifted));
			Node* wide = value;
			if(value->getType() != ty) wide = fn.zext(value, ty);
			Node* masked = fn.and_(wide, fn.constInt(ty, (I64)maskBits));
			Node* placed = masked;
			if(lv.bitOffset) placed = fn.shl(masked, fn.constInt(ty, lv.bitOffset));
			fn.store(lv.addr, fn.or_(cleared, placed), isVolatile);
			return;
		}
		fn.store(lv.addr, value, isVolatile);
	}

	Node* Emitter::offsetPtr(Function& fn, Node* base, U64 byteOff) {
		if(!byteOff) return base;
		return fn.add(base, constSize(fn, byteOff));
	}

	void Emitter::emitMemCopy(Function& fn, Node* dst, Node* src, U32 size) {
		for(U32 i = 0; i < size;) {
			U32 w = detail::alignedChunkWidth(i, size);
			Type* ty = mod.getInt(w * 8);
			Node* chunk = src ? fn.load(ty, offsetPtr(fn, src, i)) : fn.constInt(ty, 0);
			fn.store(offsetPtr(fn, dst, i), chunk);
			i += w;
		}
	}

	Node* Emitter::elemStride(Function& fn, CType ptrType) {
		CType elem = pointee(ptrType);
		if(hasVlaDim(elem)) return emitArrayByteSize(fn, elem);
		return constSize(fn, byteSize(elem));
	}

	B32 Emitter::emit(const TransUnit& unit) {
		i32 = mod.getInt(32);

		for(const FuncDef* def : unit.functions) {
			FunctionSignature sig;
			sig.type = def->type;
			sig.noInline = def->isNoInline;
			sig.align = def->align;
			auto prev = syms.functions.find(def->name);
			if(prev != syms.functions.end()) {
				sig.noInline |= prev->second.noInline;
				sig.align = std::max(sig.align, prev->second.align); // an earlier declaration may carry it
				if(def->type->unprototyped && !prev->second.type->unprototyped) {
					prev->second.noInline = sig.noInline;
					prev->second.align = sig.align;
					continue;
				}
			}
			syms.functions[def->name] = sig;
		}

		if(!registerGlobals(unit)) return false;

		for(const FuncDef* def : unit.functions) {
			if(!def->aliasOf || mod.getGlobal(def->name)) continue;
			Linkage linkage = def->isStatic ? Linkage::Internal : Linkage::External;
			mod.createAlias(def->name, *def->aliasOf, mod.getInt(8))->setLinkage(linkage);
		}

		for(const FuncDef* def : unit.functions) {
			if(def->body && !emitFunctionBody(def)) return false;
		}
		dropUnusedInlines(unit);
		return checkAliases() && !diag.failed;
	}

	// an unused inline may call functions that have no definition
	void Emitter::dropUnusedInlines(const TransUnit& unit) {
		Set<String> inlines;
		for(const FuncDef* def : unit.functions)
			if(def->isInline) inlines.insert(def->name);
		List<String> work;
		for(Function* fn : mod)
			if(!fn->getAttrs().isInternal() || !inlines.count(fn->getName()))
				work.push_back(fn->getName());
		for(const Global* g : mod.globals()) {
			for(const Reloc& r : g->getRelocs()) work.push_back(r.symbol);
			if(g->isAlias()) work.push_back(g->getAliasTarget());
		}
		Set<String> reached;
		while(!work.empty()) {
			String name = std::move(work.back());
			work.pop_back();
			if(!reached.insert(name).second) continue;
			Function* fn = mod.getFunction(name);
			if(!fn) continue;
			for(Node* n : *fn) {
				if(CallNode* c = dyn_cast<CallNode>(n); c && !c->isIndirect())
					work.push_back(c->getCallee());
				else if(GlobalNode* g = dyn_cast<GlobalNode>(n))
					work.push_back(g->getSymbol());
			}
		}
		List<Function*> funcs(mod.begin(), mod.end());
		for(Function* fn : funcs)
			if(!reached.count(fn->getName())) mod.removeFunction(fn);
	}

	B32 Emitter::checkAliases() {
		for(const Global* g : mod.globals()) {
			if(!g->isAlias()) continue;
			const String& name = g->getName();
			const String& target = g->getAliasTarget();
			const Global* t = mod.getGlobal(target);
			if((t && !t->isAlias()) || mod.getFunction(target)) continue;
			return diag.fail("alias '" + name + "' names '" + target + "', which is not defined here");
		}
		return true;
	}

	// the ir params of each parameter, an aggregate in registers spreads over its eightbytes
	List<AbiRegs> Emitter::lowerParams(const FuncDef* def, List<Type*>& paramTypes, CallAbi& abi) {
		ArgRegs free = freeArgRegs(def->type->ret);
		List<AbiRegs> regs;
		for(const Param& p : def->type->params) {
			AbiRegs r = takeArgRegs(p.type, free);
			regs.push_back(r);
			for(U32 k = 0; k < r.count; ++k) paramTypes.push_back(eightbyteType(r.cls[k]));
			if(r.count) continue;
			paramTypes.push_back(irType(p.type));
			if(isAggregate(p.type)) markByval(abi, (U32)paramTypes.size() - 1, p.type);
		}
		return regs;
	}

	void Emitter::bindFunctionParams(Function& fn,
																	 const FuncDef* def,
																	 U32 paramBase,
																	 const List<AbiRegs>& regs) {
		U32 index = paramBase;
		for(U32 i = 0; i < def->type->params.size(); ++i) {
			const Param& p = def->type->params[i];
			if(isAggregate(p.type) && regs[i].count) {
				Node* slot = bindEightbytes(fn, p.type, regs[i], index);
				if(p.name) func.scopes.set(*p.name, Local::mem(slot, p.type));
				continue;
			}
			Node* arg = fn.param(index++);
			if(!p.name) continue;
			if(isAggregate(p.type)) {
				func.scopes.set(*p.name, Local::mem(arg, p.type));
			} else if(func.addrTaken.count(*p.name) || isTopVolatile(p.type) || func.localsInMemory) {
				Node* slot = fn.alloc(irType(p.type));
				fn.store(slot, arg, isTopVolatile(p.type));
				func.scopes.set(*p.name, Local::mem(slot, p.type));
			} else {
				Function::Var v = fn.declareLocal(*p.name, arg);
				func.scopes.set(*p.name, Local::inVar(v, p.type));
				if(isPointer(p.type) && isTopRestrict(p.type)) markRestrictParam(fn, v, index - 1);
			}
		}
	}

	Node* Emitter::bindEightbytes(Function& fn, CType t, const AbiRegs& regs, U32& index) {
		Node* slot = allocBytes(fn, (U32)byteSize(t), alignOf(t));
		for(U32 k = 0; k < regs.count; ++k) {
			Node* eightbyte = fn.param(index++);
			fn.store(offsetPtr(fn, slot, 8 * k), eightbyte);
		}
		return slot;
	}

	void Emitter::markRestrictParam(Function& fn, Function::Var v, U32 index) {
		if(index >= kMaxRestrictParams) return;
		fn.getAttrs().restrictParams |= (U64)1 << index;
		func.restrictVars.push_back({v, index});
	}

	void Emitter::dropRestrictParam(Function& fn, Function::Var v) {
		for(const auto& [var, index] : func.restrictVars)
			if(var == v) fn.getAttrs().restrictParams &= ~((U64)1 << index);
	}

	B32 Emitter::emitFunctionBody(const FuncDef* def) {
		diag.function = def->name;
		B32 sretReturn = isAggregate(def->type->ret);
		List<Type*> paramTypes;
		CallAbi abi;
		if(sretReturn) {
			paramTypes.push_back(mod.getPtr());
			abi.ret = returnRegs(def->type->ret);
		}
		List<AbiRegs> regs = lowerParams(def, paramTypes, abi);
		Type* retTy = isVoidType(def->type->ret) ? nullptr : irType(def->type->ret);
		Function* fn = mod.createFunction(def->name, paramTypes, retTy);
		FunctionAttrs& attrs = fn->getAttrs();
		attrs.variadic = def->type->isVarArgs;
		attrs.noInline = syms.functions[def->name].noInline;
		attrs.align = syms.functions[def->name].align;
		attrs.linkage = def->isStatic ? Linkage::Internal : Linkage::External;
		attrs.abi = std::move(abi);

		func = {};
		func.returnType = def->type->ret;
		if(sretReturn) func.sretSlot = fn->param(0);
		U32 paramBase = sretReturn ? 1 : 0;
		collectAddrTaken(*fn, def->body);
		collectLabels(*fn, def->body);
		if(!checkVmJumps(def->body)) return false;
		func.scopes.push();
		bindFunctionParams(*fn, def, paramBase, regs);
		debugFunction(*fn, def);
		for(const Param& p : def->type->params) {
			diag.offset = p.offset;
			if(!bindVlaDims(fn, p.type)) return false;
			if(p.vlaBound && !emitExpr(*fn, p.vlaBound).node) return false;
		}
		if(!emitStmt(*fn, def->body)) return false;
		func.scopes.pop();
		// an unreachable label stays unsealed, pruneUnreachable drops it
		List<U8> reach = fn->reachableControl();
		for(auto& [name, label] : func.labels) {
			if(!reach[label.block->region->getId()]) continue;
			label.block->entryless = false;
			fn->seal(label.block);
		}
		if(!fn->blockFinished()) emitReturn(*fn, nullptr);
		keepAllocas(*fn);
		fn->setLoc(0); // nodes later passes create carry no line
		// statements emitted into unreachable blocks leave anchored nodes with a
		// null control input behind. Drop them so every backend sees a graph
		// where the anchor invariant holds even without any opt passes
		fn->pruneUnreachable();
		return true;
	}
} // namespace rat::cc
