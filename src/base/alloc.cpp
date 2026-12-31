#include <atomic>
#include <new>
#include <sys/mman.h>

#include "core.h"

namespace rat {
	namespace detail {
		constexpr U64 kRegionSize = 16 << 20;
		constexpr U64 kLowChunk = 256 << 10;
		constexpr U64 kLowEnd = 1ull << 32;

		static C8* mapPages(U64 hint, U64 bytes, I32 flags) {
			flags |= MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE;
			void* region =
					mmap(reinterpret_cast<void*>(hint), bytes, PROT_READ | PROT_WRITE, flags, -1, 0);
			if(region == MAP_FAILED) throw std::bad_alloc();
			madvise(region, bytes, MADV_HUGEPAGE);
			return static_cast<C8*>(region);
		}
	} // namespace detail

	inline U32 BlockPool::sizeClass(U64& size) {
		if(size <= kSmallClasses * kSmallStep) {
			size = alignUp(std::max<U64>(size, 1), kSmallStep);
			return (U32)(size / kSmallStep);
		}
		U32 topBit = 63 - (U32)countLeadingZeros64(size - 1);
		U32 shift = topBit - 2; // the two bits below the top one select one of 4 classes
		size = alignUp(size, 1ull << shift);
		U32 steps = (U32)(size >> shift);
		return kSmallClasses + 4 * shift + steps;
	}

	[[gnu::noinline]] void BlockPool::mapRegion(U64 size) {
		// The first regions of the heap are below 4 GB, so try a block of it first
		if(isLow) {
			U64 bytes = alignUp(size, detail::kLowChunk);
			cur = static_cast<C8*>(heapPool().take(bytes));
			end = cur + bytes;
			if(reinterpret_cast<U64>(end) <= detail::kLowEnd) return;
			heapPool().give(cur, bytes);
		}
		U64 bytes = alignUp(size, detail::kRegionSize);
		static std::atomic<U64> nextHint = 1ull << 31;
		if(isLow)
			cur = detail::mapPages(0, bytes, MAP_32BIT);
		else
			cur = detail::mapPages(nextHint.fetch_add(bytes), bytes, 0);
		end = cur + bytes;
	}

	void* BlockPool::take(U64 size) {
		FreeBlock*& head = free[sizeClass(size)];
		if(head) {
			void* block = head;
			head = head->next;
			return block;
		}
		if(size > (U64)(end - cur)) mapRegion(size);
		void* block = cur;
		cur += size;
		return block;
	}

	void BlockPool::give(void* block, U64 size) {
		FreeBlock*& head = free[sizeClass(size)];
		head = ::new (block) FreeBlock{head};
	}

	BlockPool& heapPool() {
		static thread_local BlockPool pool(false);
		return pool;
	}

	BlockPool& lowPool() {
		static thread_local BlockPool pool(true);
		return pool;
	}
} // namespace rat
