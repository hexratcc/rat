// expect: 0
// a null constant on the left still compares all 64 bits of the pointer
#include <stdint.h>

__attribute__((noinline)) int isNull(char* p) { return 0 == p; }

int main(void) {
	char* high = (char*)(uintptr_t)0x100000000ull;
	return isNull(high) || !isNull(0);
}
