#include "emit/emit.h"

namespace rat::cc {
	// a string fills an integer array whose element is one string unit wide
	B32 Emitter::checkStringElem(CType elem, U32 charSize) {
		if(!isInteger(elem) || elem.bits != charSize * 8)
			return diag.fail("string initializer requires a 'char' array");
		return true;
	}

	B32 Emitter::StoreSink::scalar(U32 off, CType dt, const Expr* e) {
		LValue lv;
		lv.type = dt;
		return store(off, lv, e);
	}
	B32 Emitter::StoreSink::bitfield(U32 off, CType dt, U32 width, U32 bitOff, const Expr* e) {
		LValue lv;
		lv.type = dt;
		lv.isBitfield = true;
		lv.bitWidth = width;
		lv.bitOffset = bitOff;
		return store(off, lv, e);
	}
	B32 Emitter::StoreSink::store(U32 off, LValue lv, const Expr* e) {
		B32 skip = false;
		if(!emit.unwrapScalarInit(e, skip))
			return false;
		if(skip)
			return true;
		Value v;
		if(!evaluate(e, v))
			return false;
		if(isStruct(v.type))
			return emit.failStructToScalar();
		lv.addr = emit.offsetPtr(fn, slot, off);
		if(isComplexType(lv.type)) {
			emit.storeComplex(fn, lv.addr, lv.type, v);
			return true;
		}
		Node* val = emit.convert(fn, v.node, v.type, lv.type);
		emit.storeLValue(fn, lv, val);
		return true;
	}
	B32 Emitter::StoreSink::charArray(U32 base, CType elem, U32 count, const Expr* e) {
		U32 unitBytes = e->str.charSize;
		if(!emit.checkStringElem(elem, unitBytes))
			return false;
		const String& bytes = *e->str.bytes;
		Type* i8 = emit.mod.getInt(8);
		U32 n = std::min((U32)bytes.size(), count * unitBytes);
		for(U32 i = 0; i < n; ++i)
			fn.store(emit.offsetPtr(fn, slot, base + i), fn.constInt(i8, (U8)bytes[i]));
		return true;
	}
	B32 Emitter::StoreSink::structCopy(U32 off, CType ty, const Expr* e) {
		Value v;
		if(!evaluate(e, v))
			return false;
		emit.emitMemCopy(fn, emit.offsetPtr(fn, slot, off), v.node, ty.strukt->size);
		return true;
	}
	B32 Emitter::StoreSink::evaluate(const Expr* e, Value& v) {
		auto it = evaluated.find(e);
		if(it == evaluated.end())
			it = evaluated.emplace(e, emit.emitExpr(fn, e)).first;
		v = it->second;
		return v.node != nullptr;
	}

	void Emitter::encodeFloatBytes(CType dt, F80 v, List<U8>& out) {
		F32 f = (F32)v;
		F64 d = (F64)v;
		const U8* p = (const U8*)&v; // x86 extended precision, 10 bytes padded to 16
		if(dt.bits == 32)
			p = (const U8*)&f;
		else if(dt.bits == 64)
			p = (const U8*)&d;
		U32 size = byteSize(dt);
		for(U32 i = 0; i < size; ++i)
			out.push_back(i < 10 ? p[i] : (U8)0);
	}

	namespace detail {
		void writeLittleEndian(List<U8>& out, U32 off, U64 value, U32 size) {
			for(U32 b = 0; b < size; ++b)
				out[off + b] = (U8)(value >> (8 * b));
		}
	} // namespace detail

	// constant scalar -> bytes at off, or an address reloc there, no diagnostics of its own
	B32 Emitter::writeConstScalar(List<U8>& img, U32 off, CType dt, const Expr* e, B32 addrFits) {
		if(isFloating(dt)) {
			F80 fv = 0;
			if(!folder.evalFloat(e, fv))
				return false;
			List<U8> bytes;
			encodeFloatBytes(dt, fv, bytes);
			for(U32 b = 0; b < bytes.size() && off + b < img.size(); ++b)
				img[off + b] = bytes[b];
			return true;
		}
		I64 iv = 0;
		if(folder.evalAs(e, dt, iv)) {
			detail::writeLittleEndian(img, off, (U64)iv, byteSize(dt));
			return true;
		}
		String sym;
		I64 add = 0;
		if(!addrFits || !evalAddrConst(e, sym, add))
			return false;
		data.setReloc(off, sym, add);
		return true;
	}

	B32 Emitter::ImageSink::scalar(U32 off, CType dt, const Expr* e) {
		B32 skip = false;
		if(!emit.unwrapScalarInit(e, skip))
			return false;
		if(skip)
			return true;
		if(!emit.writeConstScalar(img, off, dt, e, isPointer(dt)))
			return emit.failNonConstInit();
		return true;
	}

	B32 Emitter::ImageSink::bitfield(U32 off, CType dt, U32 width, U32 bitOff, const Expr* e) {
		B32 skip = false;
		if(!emit.unwrapScalarInit(e, skip))
			return false;
		if(skip)
			return true;
		I64 v = 0;
		if(!emit.folder.evalAs(e, dt, v))
			return emit.failNonConstInit();
		U32 sz = emit.byteSize(dt);
		U64 maskBits = width >= 64 ? ~0ull : ((1ull << width) - 1);
		U64 placed = ((U64)v & maskBits) << bitOff;
		U64 unit = 0;
		for(U32 b = 0; b < sz; ++b)
			unit |= (U64)img[off + b] << (8 * b);
		unit = (unit & ~(maskBits << bitOff)) | placed;
		detail::writeLittleEndian(img, off, unit, sz);
		return true;
	}

	B32 Emitter::ImageSink::charArray(U32 base, CType elem, U32 count, const Expr* e) {
		U32 unitBytes = e->str.charSize;
		if(!emit.checkStringElem(elem, unitBytes))
			return false;
		const String& bytes = *e->str.bytes;
		U32 n = std::min((U32)bytes.size(), count * unitBytes);
		for(U32 i = 0; i < n; ++i)
			img[base + i] = (U8)bytes[i];
		return true;
	}

	B32 Emitter::ImageSink::structCopy(U32, CType, const Expr*) { return emit.failNonConstInit(); }

	B32 Emitter::InitSink::scalar(U32, CType, const Expr*) { return true; }
	B32 Emitter::InitSink::bitfield(U32, CType, U32, U32, const Expr*) { return true; }
	B32 Emitter::InitSink::charArray(U32, CType, U32, const Expr*) { return true; }
	B32 Emitter::InitSink::structCopy(U32, CType, const Expr*) { return true; }

	// flexible array member length, from a dry run of the real walk
	U32 Emitter::flexElemCount(const StructType* st, const Expr* init) {
		if(!init)
			return 0;
		DryRunDiag dryRun(diag);
		InitSink sink;
		U32 extent = 0;
		initStructInit(sink, 0, st, init, UINT32_MAX, &extent);
		return extent;
	}
} // namespace rat::cc
