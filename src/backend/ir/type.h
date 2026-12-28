#pragma once

#include "core.h"

#include <iosfwd>

namespace rat {
	struct Type {
		enum Kind {
			Control, // For control tokens
			Memory,	 // For memory states
			Int,
			Float,
			Ptr,
			Tuple, // multi-result producers (Start/If/Call), reached via Proj
			Array,
			Vec
		};

		Type(Kind kind, U32 bits, List<Type*> elements);
		U32 getUid() const { return uid; }

		B32 isControl() const { return kind == Control; }
		B32 isMemory() const { return kind == Memory; }
		B32 isInt() const { return kind == Int; }
		B32 isInt(U32 width) const { return kind == Int && bits == width; }
		B32 isFloat() const { return kind == Float; }
		B32 isPtr() const { return kind == Ptr; }
		B32 isTuple() const { return kind == Tuple; }
		B32 isVec() const { return kind == Vec; }
		B32 isData() const { return isInt() || isFloat() || isPtr() || isVec(); }

		U32 getIntWidth() const { return bits; }
		U32 getFloatWidth() const { return bits; }
		Type* getTupleElement(U32 index) const { return elements[index]; }
		U32 getTupleElementCount() const { return (U32)elements.size(); }

		Type* getVecElement() const { return elements[0]; }
		U32 getVecLanes() const { return bits; }

		U32 byteSize(U32 ptrBytes) const;
		U32 scalarBits(U32 ptrBytes) const; // of an int, float or ptr, else 0

		void print(std::ostream& os) const;
		String str() const;
	private:
		friend struct TypeContext;

		Kind kind;
		U32 bits; // width, or the count of an Array or Vec
		U32 uid = 0;
		List<Type*> elements; // tuple elements, or the one element of an Array or Vec
	};

	// interning context for types
	struct TypeContext {
		TypeContext();

		Type* getControl() { return control; }
		Type* getMemory() { return memory; }
		Type* getPtr() { return ptr; }
		Type* getInt(U32 bits) { return internScalar(ints, Type::Int, bits); }
		Type* getFloat(U32 bits) { return internScalar(floats, Type::Float, bits); }
		Type* getBool() { return getInt(1); }
		Type* getTuple(const List<Type*>& elements);
		Type* getArray(Type* element, U32 count);
		Type* getVec(Type* element, U32 lanes);
	protected:
		Arena arena;
	private:
		Type* make(Type::Kind kind, U32 bits, List<Type*> elements);
		Type* internElem(List<Type*>& pool, Type::Kind kind, Type* element, U32 count);
		Type* internScalar(Map<U32, Type*>& pool, Type::Kind kind, U32 bits);

		U32 nextUid = 0;
		Type* control = nullptr;
		Type* memory = nullptr;
		Type* ptr = nullptr;
		List<Type*> tuples;
		List<Type*> arrays;
		List<Type*> vecs;
		Map<U32, Type*> ints;
		Map<U32, Type*> floats;
	};

	// a bitcast between from and to keeps all bits, both are 32 or 64-bit int, float or ptr
	B32 bitcastable(const Type* from, const Type* to, U32 ptrBytes);
} // namespace rat
