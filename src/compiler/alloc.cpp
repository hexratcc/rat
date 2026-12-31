#include <new>

#include "core.h"

void* operator new(size_t size) { return rat::heapPool().take(size); }

// The size is unknown, so the block is not reused
void operator delete(void*) noexcept {}
void operator delete[](void*) noexcept {}

void operator delete(void* p, size_t size) noexcept {
	if(p) rat::heapPool().give(p, size);
}
void operator delete[](void* p, size_t size) noexcept { operator delete(p, size); }
