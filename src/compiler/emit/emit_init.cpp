#include "emit/emit.h"

namespace rat::cc {
	const Expr* Emitter::peelAggregateCompound(const Expr* el) {
		if(el->kind != ExprKind::CompoundLit || isArrayType(el->compound.type))
			return el;
		return el->compound.init;
	}

	// direct member a field designator names, a name inside an unnamed member gives that member
	I64 Emitter::memberIndex(const StructType* st, const Designator& des) {
		if(des.isIndex) {
			diag.fail("array designator in a struct initializer");
			return -1;
		}
		const List<Field>& fields = st->fields;
		for(U32 cur = 0; cur < fields.size();) {
			U32 span = detail::memberSpan(fields[cur]);
			for(U32 i = cur; i < cur + span; ++i)
				if(fields[i].name && *fields[i].name == *des.field)
					return (I64)cur;
			cur += span;
		}
		diag.fail("no field named '" + *des.field + "' in the struct");
		return -1;
	}

	B32 Emitter::unwrapScalarInit(const Expr*& e, B32& skip) {
		skip = false;
		if(e->kind != ExprKind::InitList)
			return true;
		if(e->args.empty()) {
			skip = true;
			return true;
		}
		if(e->args.size() != 1 || e->designators[0].isSet)
			return diag.fail("invalid initializer for a scalar");
		e = e->args[0];
		return true;
	}

	// highest outer index + 1, from a dry run of the real walk
	U32 Emitter::initArrayCount(CType elem, const Expr* init) {
		DryRunDiag dryRun(diag);
		InitSink sink;
		U32 extent = 0;
		B32 ok = initArrayInit(sink, 0, elem, UINT32_MAX, init, &extent);
		// the real walk must reach the element that failed
		if(!ok)
			extent = std::max(extent, 1u);
		return extent;
	}

	namespace detail {
		// fields one direct member takes in the lifted field list
		U32 memberSpan(const Field& f) {
			if(f.anonGroup)
				return (U32)f.anonGroup->fields.size();
			return 1;
		}

		// an array of non-pointer scalars takes a string whole
		B32 takesWholeString(CType elem) {
			return !isPointer(elem) && !isArrayType(elem) && !isStruct(elem);
		}
	} // namespace detail

	Emitter::InitCursor::InitCursor(const Expr* init)
	: list(init),
		end(init->args.size()) {
		seek(0);
	}
	B32 Emitter::InitCursor::done() const { return pos >= end; }
	const Expr* Emitter::InitCursor::value() const { return list->args[pos]; }
	void Emitter::InitCursor::next() { seek(pos + 1); }
	void Emitter::InitCursor::seek(U32 at) {
		pos = at;
		des = nullptr;
		if(!done() && list->designators[pos].isSet)
			des = &list->designators[pos];
	}

	B32 Emitter::initStructInit(InitSink& sink,
															U32 base,
															const StructType* st,
															const Expr* init,
															U32 flexCount,
															U32* flexExtent) {
		if(init->kind != ExprKind::InitList)
			return diag.fail("expected a brace initializer for struct '" + st->tag + "'");
		InitCursor src(init);
		if(!initStruct(sink, base, st, src, true, flexCount, flexExtent))
			return false;
		if(src.done())
			return true;
		if(st->isUnion)
			return diag.fail("too many initializers for the union");
		return diag.fail("too many initializers for the struct");
	}

	B32 Emitter::initStruct(InitSink& sink,
													U32 base,
													const StructType* st,
													InitCursor& src,
													B32 owner,
													U32 flexCount,
													U32* flexExtent) {
		U32 start = src.pos;
		U32 cur = 0;
		while(!src.done()) {
			if(src.des && !owner && src.pos != start)
				break;
			if(src.des && !selectMember(st, src, cur))
				return false;
			if(cur >= st->fields.size())
				break;
			U32 at = src.pos;
			if(!initMember(sink, base, st, cur, src, flexCount, flexExtent))
				return false;
			// a zero size member takes nothing, the owner reports the value as excess
			if(src.pos == at)
				break;
			cur += detail::memberSpan(st->fields[cur]);
			// a union takes one member, a later designator may pick another
			if(st->isUnion)
				cur = (U32)st->fields.size();
		}
		return true;
	}

	// cur becomes the direct member the designator names
	// a name inside an unnamed member stays for the walk of that member
	B32 Emitter::selectMember(const StructType* st, InitCursor& src, U32& cur) {
		I64 member = memberIndex(st, *src.des);
		if(member < 0)
			return false;
		cur = (U32)member;
		if(!st->fields[cur].anonGroup)
			src.des = src.des->next;
		return true;
	}

	B32 Emitter::initMember(InitSink& sink,
													U32 base,
													const StructType* st,
													U32 cur,
													InitCursor& src,
													U32 flexCount,
													U32* flexExtent) {
		const Field& f = st->fields[cur];
		U32 off = base + f.offset;
		const Expr* el = src.value();
		if(f.anonGroup) {
			// the group offsets count from its start, which may be an unnamed bitfield
			U32 groupBase = off - (U32)f.anonGroup->fields[0].offset;
			if(src.des || el->kind != ExprKind::InitList)
				return initStruct(sink, groupBase, f.anonGroup, src, false);
			src.next();
			return initStructInit(sink, groupBase, f.anonGroup, el);
		}
		if(f.isBitfield() && !src.des) {
			src.next();
			return sink.bitfield(off, f.type, f.bitWidth, f.bitOffset, el);
		}
		B32 flexible = isArrayType(f.type) && f.type.array->count == 0 && cur + 1 == st->fields.size();
		if(flexible)
			return initArrayObject(sink, off, arrayElem(f.type), flexCount, src, flexExtent);
		return initObject(sink, off, f.type, src);
	}

	B32 Emitter::initArrayInit(
			InitSink& sink, U32 base, CType elem, U32 count, const Expr* init, U32* extent) {
		if(init->kind != ExprKind::InitList)
			return diag.fail("expected a brace initializer for an array");
		InitCursor src(init);
		const List<Expr*>& els = init->args;
		B32 bracedString = els.size() == 1 && !src.des && els[0]->kind == ExprKind::StrLit;
		if(bracedString && detail::takesWholeString(elem))
			return initArrayObject(sink, base, elem, count, src, extent);
		if(!initArray(sink, base, elem, count, src, true, extent))
			return false;
		if(!src.done())
			return diag.fail("too many initializers for the array");
		return true;
	}

	B32 Emitter::initArray(
			InitSink& sink, U32 base, CType elem, U32 count, InitCursor& src, B32 owner, U32* extent) {
		U32 esz = byteSize(elem);
		U32 start = src.pos;
		U32 cur = 0;
		while(!src.done()) {
			const Designator* des = src.des;
			if(des && !owner && src.pos != start)
				break;
			U32 last = cur;
			if(des && !designatedRange(*des, count, cur, last))
				return false;
			if(cur >= count)
				break;
			U32 at = src.pos;
			const Designator* rest = nullptr; // the part of the designator inside the element
			if(des)
				rest = des->next;
			// a GNU range repeats only its own value, the list goes on in the last element
			U32 end = src.end;
			for(U32 k = cur; k <= last; ++k) {
				src.seek(at);
				src.des = rest;
				if(k < last)
					src.end = at + 1;
				if(extent && k >= *extent)
					*extent = k + 1;
				B32 ok = initObject(sink, base + k * esz, elem, src);
				src.end = end;
				if(!ok)
					return false;
			}
			// a zero size element takes nothing
			if(src.pos == at)
				break;
			cur = last + 1;
		}
		return true;
	}

	// indexes an array designator selects, a GNU range selects several
	B32 Emitter::designatedRange(const Designator& des, U32 count, U32& first, U32& last) {
		if(!des.isIndex)
			return diag.fail("field designator in an array initializer");
		I64 end = std::max(des.index, des.rangeEnd);
		if(end >= (I64)count)
			return diag.fail("array index in initializer exceeds array bounds");
		first = (U32)des.index;
		last = (U32)end;
		return true;
	}

	// one object from the list, src.des is the rest of a designator that leads into it
	B32 Emitter::initObject(InitSink& sink, U32 base, CType ty, InitCursor& src) {
		const Expr* e = src.value();
		if(isArrayType(ty))
			return initArrayObject(sink, base, arrayElem(ty), ty.array->count, src);
		if(isStruct(ty) && !src.des) {
			if(e->kind == ExprKind::InitList) {
				src.next();
				return initStructInit(sink, base, ty.strukt, e);
			}
			// a value of the same struct is copied, a compound literal is walked as its list
			CType et = valueType(e->type);
			if(isStruct(et) && et.strukt == ty.strukt) {
				src.next();
				const Expr* peeled = peelAggregateCompound(e);
				if(peeled != e)
					return initStructInit(sink, base, ty.strukt, peeled);
				return sink.structCopy(base, ty, e);
			}
		}
		// a value of another type starts a brace elided walk
		if(isStruct(ty))
			return initStruct(sink, base, ty.strukt, src, false);
		if(src.des)
			return diag.fail("designator selects a sub-object of a scalar");
		src.next();
		return sink.scalar(base, ty, e);
	}

	B32 Emitter::initArrayObject(
			InitSink& sink, U32 base, CType elem, U32 count, InitCursor& src, U32* extent) {
		const Expr* e = src.value();
		if(src.des)
			return initArray(sink, base, elem, count, src, false, extent);
		if(e->kind == ExprKind::InitList) {
			src.next();
			return initArrayInit(sink, base, elem, count, e, extent);
		}
		B32 wholeString = detail::takesWholeString(elem);
		if(wholeString && e->kind == ExprKind::StrLit) {
			src.next();
			if(extent)
				*extent = std::max(*extent, (U32)(e->str.bytes->size() / e->str.charSize) + 1);
			return sink.charArray(base, elem, count, e);
		}
		if(wholeString && isArrayType(e->type))
			return diag.fail("expected a brace initializer for an array");
		return initArray(sink, base, elem, count, src, false, extent);
	}
} // namespace rat::cc
