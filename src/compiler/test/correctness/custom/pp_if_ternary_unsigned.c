// expect: 1
// #if ?: converts its arms, so an unsigned arm makes the result unsigned
int main(void) {
#if (1 ? -1 : 0u) > 0
	return 1;
#else
	return 0;
#endif
}
