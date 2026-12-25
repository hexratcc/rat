// expect: 0
// a constant cast to a pointer extends by the sign of its type
int main(void) {
	if((long)(void*)(int)0xFFFFFFFF != -1) return 1;
	if((long)(void*)0xFFFFFFFFu != 0xFFFFFFFF) return 2;
	return 0;
}
