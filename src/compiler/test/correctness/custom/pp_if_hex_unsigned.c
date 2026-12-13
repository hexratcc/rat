// expect: 7
// #if constants that intmax_t cannot hold are unsigned, INT64_MAX stays signed
int main(void) {
	int r = 0;
#if 0xFFFFFFFFFFFFFFFF / 2 == 0x7FFFFFFFFFFFFFFF
	r += 1;
#endif
#if 01000000000000000000000 >> 63 == 1
	r += 2;
#endif
#if -0x7FFFFFFFFFFFFFFF < 0
	r += 4;
#endif
	return r;
}
