#pragma once

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace rat {
	using U8 = uint8_t;
	using U16 = uint16_t;
	using U32 = uint32_t;
	using U64 = uint64_t;

	using I8 = int8_t;
	using I32 = int32_t;
	using I64 = int64_t;

	using F32 = float;
	using F64 = double;
	using F80 = long double;

	using C8 = char;
	using B32 = uint32_t;

	constexpr U32 kPtrBytes = 8;

	inline I32 countTrailingZeros64(U64 v) { return __builtin_ctzll(v); }

	inline I32 countLeadingZeros64(U64 v) { return __builtin_clzll(v); }

	using String = std::string;
	template <typename Type> using List = std::vector<Type>;
	template <typename Key> using Set = std::unordered_set<Key>;
	template <typename Key, typename Value> using Map = std::unordered_map<Key, Value>;
	template <typename Type> using UniquePtr = std::unique_ptr<Type>;
	template <typename First, typename Second> using Pair = std::pair<First, Second>;

	// list of trivially copyable values, inline up to N, then on the heap with the inline storage
	// holding the heap pointer
	template <typename T, U32 N> struct SmallList {
		static_assert(sizeof(T) * N >= sizeof(T*), "inline storage holds the heap pointer");

		SmallList() = default;
		SmallList(std::initializer_list<T> l) { assign(l.begin(), l.end()); }
		SmallList(const SmallList& o) { *this = o; }
		SmallList(SmallList&& o) noexcept { *this = std::move(o); }
		~SmallList() { release(); }

		SmallList& operator=(const SmallList& o) {
			if(this == &o) return *this;
			if(o.cap == N)
				take(o);
			else
				assign(o.begin(), o.end());
			return *this;
		}

		SmallList& operator=(SmallList&& o) noexcept {
			if(this == &o) return *this;
			take(o);
			o.cap = N; // a heap block now belongs to this
			o.n = 0;
			return *this;
		}

		T* begin() { return cap == N ? buf : heap(); }
		T* end() { return begin() + n; }
		const T* begin() const { return cap == N ? buf : heap(); }
		const T* end() const { return begin() + n; }
		U32 size() const { return n; }
		B32 empty() const { return n == 0; }
		T& operator[](U32 i) { return begin()[i]; }
		const T& operator[](U32 i) const { return begin()[i]; }
		T& back() { return begin()[n - 1]; }
		B32 operator==(const SmallList& o) const {
			return std::equal(begin(), end(), o.begin(), o.end());
		}
		B32 allSame() const { return std::count(begin(), end(), begin()[0]) == n; }
		void clear() { n = 0; }
		void pop_back() { --n; }

		void push_back(const T& x) {
			if(n == cap) reserve(2 * cap);
			begin()[n] = x;
			++n;
		}

		void assign(const T* b, const T* e) {
			n = 0;
			reserve((U32)(e - b));
			std::copy(b, e, begin());
			n = (U32)(e - b);
		}

		void reserve(U32 c) {
			if(c <= cap) return;
			T* p = new T[c];
			std::copy(begin(), end(), p);
			release();
			std::memcpy((void*)buf, (const void*)&p, sizeof(T*));
			cap = c;
		}
	private:
		T* heap() const {
			T* p;
			std::memcpy((void*)&p, (const void*)buf, sizeof(T*));
			return p;
		}

		void take(const SmallList& o) {
			release();
			std::memcpy((void*)buf, (const void*)o.buf, sizeof(buf));
			n = o.n;
			cap = o.cap;
		}

		void release() {
			if(cap != N) delete[] heap();
			cap = N;
		}

		T buf[N];
		U32 n = 0;
		U32 cap = N;
	};

	template <typename T> struct Span {
		using Element = std::remove_const_t<T>;

		Span() = default;
		Span(T* ptr, U32 count)
		: ptr(ptr),
			count(count) {}
		Span(const List<Element>& list)
		: Span(list.data(), (U32)list.size()) {}
		Span(std::initializer_list<Element> list)
		: Span(std::data(list), (U32)list.size()) {}
		template <U32 N>
		Span(const SmallList<Element, N>& list)
		: Span(list.begin(), list.size()) {}

		T* begin() const { return ptr; }
		T* end() const { return ptr + count; }
		U32 size() const { return count; }
		B32 empty() const { return count == 0; }
		T& operator[](U32 i) const { return ptr[i]; }
		T& back() const { return ptr[count - 1]; }

		T* ptr = nullptr;
		U32 count = 0;
	};

	inline I64 signExtend(I64 v, U32 w) {
		if(w == 0 || w >= 64) return v;
		U32 shift = 64 - w;
		return (I64)((U64)v << shift) >> shift;
	}

	// the one form of a w-bit constant, sign extended, but an i1 is 0 or 1
	inline I64 normalizeConst(I64 v, U32 w) {
		if(w == 1) return v & 1;
		return signExtend(v, w);
	}

	// a is a power of two
	constexpr U64 alignUp(U64 v, U64 a) { return (v + a - 1) & ~(a - 1); }

	namespace detail {
		constexpr U64 kDefaultChunk = 8192;

		template <typename T> void destroy(void* p) { static_cast<T*>(p)->~T(); }

		// Groups the values of in by key in stable order. The values of key k start at out[first[k]]
		template <typename T>
		void groupBy(const List<Pair<U32, T>>& in, U32 nk, List<U32>& first, List<T>& out) {
			first.assign(nk + 1, 0);
			for(const auto& [k, x] : in) ++first[k + 1];
			for(U32 k = 0; k < nk; ++k) first[k + 1] += first[k];
			List<U32> pos(first.begin(), first.end() - 1);
			out.resize(in.size());
			for(const auto& [k, x] : in) out[pos[k]++] = x;
		}
	} // namespace detail

	template <typename Flag> struct Flags {
		using Bits = std::underlying_type_t<Flag>;

		constexpr Flags(std::initializer_list<Flag> flags = {}) {
			for(Flag flag : flags) set(flag);
		}

		constexpr B32 has(Flag flag) const { return (bits & (Bits)flag) != 0; }
		constexpr B32 empty() const { return bits == 0; }
		constexpr void set(Flag flag, B32 on = true) {
			bits &= (Bits) ~(Bits)flag;
			if(on) bits |= (Bits)flag;
		}
	private:
		Bits bits = 0;
	};

	// Allocates blocks from mapped regions. give needs the same size as take
	struct BlockPool {
		constexpr explicit BlockPool(B32 isLow)
		: isLow(isLow) {}

		void* take(U64 size);
		void give(void* block, U64 size);
	private:
		static U32 sizeClass(U64& size); // also rounds size up to the size of its class
		void mapRegion(U64 size);

		struct FreeBlock {
			FreeBlock* next;
		};

		static constexpr U64 kSmallStep = 16;
		static constexpr U32 kSmallClasses = 64; // larger sizes have 4 classes per doubling

		FreeBlock* free[kSmallClasses + 4 * 64] = {};
		C8* cur = nullptr;
		C8* end = nullptr;
		B32 isLow;
	};

	// TODO: The pools are per thread, and their memory is not released when the thread ends
	BlockPool& heapPool();
	BlockPool& lowPool();

	// A 32-bit pointer to memory from lowPool
	// TODO: The IR and the types of a file must fit in about 3 GB. Scaled pointers would lift this
	template <typename T> struct LowPtr {
		LowPtr() = default;
		constexpr LowPtr(std::nullptr_t)
		: address(0) {}
		LowPtr(T* target)
		: address((U32) reinterpret_cast<U64>(target)) {}

		constexpr T* get() const { return reinterpret_cast<T*>((U64)address); }
		constexpr operator T*() const { return get(); }
		constexpr T* operator->() const { return get(); }
	private:
		U32 address;
	};

	struct Arena {
		explicit Arena(BlockPool& pool = heapPool())
		: pool(pool) {}
		~Arena() {
			for(auto it = dtors.rbegin(); it != dtors.rend(); ++it) it->run(it->obj);
			for(auto [chunk, size] : chunks) pool.give(chunk, size);
		}

		Arena(const Arena&) = delete;
		Arena& operator=(const Arena&) = delete;

		template <typename T, typename... Args> T* make(Args&&... args) {
			void* mem = allocate(sizeof(T), alignof(T));
			T* obj = ::new (mem) T(std::forward<Args>(args)...);
			constexpr B32 hasDtor = !std::is_trivially_destructible_v<T>;
			if constexpr(hasDtor) dtors.push_back({obj, detail::destroy<T>});
			return obj;
		}

		template <typename T> T* makeArray(U64 count) {
			static_assert(std::is_trivially_destructible_v<T>, "arena arrays are never destroyed");
			if(count == 0) return nullptr;
			return static_cast<T*>(allocate(sizeof(T) * count, alignof(T)));
		}

		const C8* internString(const C8* s, U64 len) {
			C8* p = makeArray<C8>(len + 1);
			if(len) std::memcpy(p, s, len);
			p[len] = '\0';
			return p;
		}
	private:
		[[gnu::cold]] void addChunk(U64 size) {
			void* chunk = pool.take(size);
			chunks.push_back({chunk, size});
			cur = reinterpret_cast<U64>(chunk);
			end = cur + size;
		}

		void* allocate(U64 size, U64 align) {
			U64 start = alignUp(cur, align);
			if(start + size > end) {
				addChunk(std::max(size + align, detail::kDefaultChunk));
				start = alignUp(cur, align);
			}
			cur = start + size;
			return reinterpret_cast<void*>(start);
		}

		struct Dtor {
			void* obj;
			void (*run)(void*);
		};

		BlockPool& pool;
		List<Pair<void*, U64>> chunks;
		U64 cur = 0; // addresses in the last chunk
		U64 end = 0;
		List<Dtor> dtors;
	};

	// A list in an arena. Growth does not free the old storage. A new list must be zeroed
	template <typename T> struct ArenaList {
		T* items;
		U32 count;
		U32 capacity;

		T* begin() const { return items; }
		T* end() const { return items + count; }
		U32 size() const { return count; }
		B32 empty() const { return count == 0; }
		T& operator[](U32 i) const { return items[i]; }
		T& back() const { return items[count - 1]; }

		void push(Arena& arena, const T& value) {
			if(count == capacity) {
				capacity = std::max(capacity * 2, 2u);
				T* grown = arena.makeArray<T>(capacity);
				std::uninitialized_copy(begin(), end(), grown);
				items = grown;
			}
			::new (&items[count]) T(value);
			++count;
		}
	};
} // namespace rat
