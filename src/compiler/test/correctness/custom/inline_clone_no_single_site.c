// expect: 0
// big has one call, in wrap. wrap inlines twice, and the two clones of that call do not get the
// larger budget of a single call site, as that would copy big twice
#define LOOP(s)                                                \
	for(int i = 0; i < n; i++) {                                 \
		s = s * 31 + i;                                            \
		if(s & 1)                                                  \
			s ^= i << 3;                                             \
		else                                                       \
			s += i >> 1;                                             \
		s = (s << 5) - (s >> 2) + (i * 7 ^ n);                     \
		s = s % 1000003 + (s / 7) - (i & 3 ? i * 5 : i - 9);       \
		s = (s & 0xffff) * 3 + (s >> 16) - (n << 2) + (i | 5);     \
	}

static int big(void* callerFrame, int mode, int n) {
	int s = n;
	if(mode) {
		LOOP(s)
	}
	LOOP(s)
	LOOP(s)
	return (__builtin_frame_address(0) == callerFrame) * 1000000 + s % 1000;
}

static int wrap(void* callerFrame, int mode, int n) { return big(callerFrame, mode, n); }

int main(void) {
	void* frame = __builtin_frame_address(0);
	int inlined = wrap(frame, 0, 9) / 1000000 + wrap(frame, 0, 8) / 1000000;
	return inlined != 0;
}
