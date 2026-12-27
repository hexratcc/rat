// expect: 0
// a static function called once is inlined up to a larger size. One called twice, one whose
// address is taken in a global, in code or by an alias, and an external one keep their frame
typedef int (*Fn)(void*, int);

#define BODY                                                   \
	int s = n;                                                   \
	for(int i = 0; i < n; i++) {                                 \
		s = s * 31 + i;                                            \
		if(s & 1)                                                  \
			s ^= i << 3;                                             \
		else                                                       \
			s += i >> 1;                                             \
		s = (s << 5) - (s >> 2) + (i * 7 ^ n);                     \
		s = s % 1000003 + (s / 7) - (i & 3 ? i * 5 : i - 9);       \
		s = (s & 0xffff) * 3 + (s >> 16) - (n << 2) + (i | 5);     \
	}                                                            \
	return (__builtin_frame_address(0) == callerFrame) * 1000000 + s % 1000;

static int once(void* callerFrame, int n) { BODY }
static int twice(void* callerFrame, int n) { BODY }
static int inTable(void* callerFrame, int n) { BODY }
static int inCode(void* callerFrame, int n) { BODY }
static int inAlias(void* callerFrame, int n) { BODY }
int external(void* callerFrame, int n) { BODY }

Fn table[] = {inTable};
Fn volatile addressInCode;
int aliasOfInAlias(void* callerFrame, int n) __attribute__((alias("inAlias")));

int main(void) {
	void* frame = __builtin_frame_address(0);
	int inlinedOnce = once(frame, 9) / 1000000;
	int inlinedTwice = twice(frame, 9) / 1000000 + twice(frame, 8) / 1000000;
	int inlinedTable = inTable(frame, 9) / 1000000;
	addressInCode = inCode;
	int inlinedCode = inCode(frame, 9) / 1000000;
	int inlinedAlias = inAlias(frame, 9) / 1000000;
	int inlinedExternal = external(frame, 9) / 1000000;
	int others = inlinedTwice + inlinedTable + inlinedCode + inlinedAlias + inlinedExternal;
	return !(inlinedOnce == 1 && others == 0);
}
