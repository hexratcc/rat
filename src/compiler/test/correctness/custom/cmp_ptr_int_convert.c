// expect: 0
// the integer converts to the pointer type like gcc, a narrow one extends by its signedness
__attribute__((noinline)) int sameUnsigned(char* p, unsigned u) { return p == u; }
__attribute__((noinline)) int differentInt(char* p, int i) { return i != p; }

int main(void) {
	if(sameUnsigned((char*)0x1ffffffffUL, 0xffffffffu)) return 1;
	if(!sameUnsigned((char*)0xffffffffUL, 0xffffffffu)) return 2;
	if(differentInt((char*)-1L, -1)) return 3;
	if(!differentInt((char*)0xffffffffUL, -1)) return 4;
	return 0;
}
