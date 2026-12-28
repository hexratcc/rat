#include "ir/type.h"

#include <sstream>

namespace rat {
	Type::Type(Kind kind, U32 bits, List<Type*> elements)
	: kind(kind),
		bits(bits),
		elements(std::move(elements)) {}

	U32 Type::byteSize(U32 ptrBytes) const {
		switch(kind) {
		case Int:
		case Float: return (bits + 7) / 8;
		case Ptr: return ptrBytes;
		case Array:
		case Vec: return bits * elements[0]->byteSize(ptrBytes);
		default: return 0;
		}
	}

	U32 Type::scalarBits(U32 ptrBytes) const {
		if(isPtr()) return 8 * ptrBytes;
		return (isInt() || isFloat()) ? bits : 0;
	}

	void Type::print(std::ostream& os) const {
		switch(kind) {
		case Control: os << "ctrl"; return;
		case Memory: os << "mem"; return;
		case Int: os << 'i' << bits; return;
		case Float: os << 'f' << bits; return;
		case Ptr: os << "ptr"; return;
		case Tuple:
			os << '(';
			for(U32 i = 0; i < elements.size(); ++i) {
				if(i) os << ", ";
				elements[i]->print(os);
			}
			os << ')';
			return;
		case Array:
		case Vec:
			os << (kind == Array ? '[' : '<') << bits << " x ";
			elements[0]->print(os);
			os << (kind == Array ? ']' : '>');
			return;
		}
	}

	String Type::str() const {
		std::ostringstream os;
		print(os);
		return os.str();
	}

	Type* TypeContext::make(Type::Kind kind, U32 bits, List<Type*> elements) {
		Type* t = arena.make<Type>(kind, bits, std::move(elements));
		t->uid = nextUid++;
		return t;
	}

	TypeContext::TypeContext() {
		control = make(Type::Control, 0, {});
		memory = make(Type::Memory, 0, {});
		ptr = make(Type::Ptr, 0, {});
	}

	Type* TypeContext::internElem(List<Type*>& pool, Type::Kind kind, Type* element, U32 count) {
		for(Type* existing : pool)
			if(existing->elements[0] == element && existing->bits == count) return existing;
		Type* t = make(kind, count, {element});
		pool.push_back(t);
		return t;
	}

	Type* TypeContext::internScalar(Map<U32, Type*>& pool, Type::Kind kind, U32 bits) {
		auto [it, fresh] = pool.try_emplace(bits, nullptr);
		if(fresh) it->second = make(kind, bits, {});
		return it->second;
	}

	Type* TypeContext::getTuple(const List<Type*>& elements) {
		for(Type* existing : tuples)
			if(existing->elements == elements) return existing;
		Type* t = make(Type::Tuple, 0, elements);
		tuples.push_back(t);
		return t;
	}

	Type* TypeContext::getArray(Type* element, U32 count) {
		return internElem(arrays, Type::Array, element, count);
	}

	Type* TypeContext::getVec(Type* element, U32 lanes) {
		return internElem(vecs, Type::Vec, element, lanes);
	}

	B32 bitcastable(const Type* from, const Type* to, U32 ptrBytes) {
		U32 bits = from->scalarBits(ptrBytes);
		return bits == to->scalarBits(ptrBytes) && (bits == 32 || bits == 64);
	}
} // namespace rat
