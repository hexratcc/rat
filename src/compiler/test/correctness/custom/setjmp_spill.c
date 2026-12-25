// expect: 0
// a value from before setjmp is still there after longjmp, also when it is spilled
#include <setjmp.h>
#define NI __attribute__((noinline))

static jmp_buf env, turns[2];
static void* buf[5];

NI int use(int a) { return a; }
NI double twice(double a) { return a * 2; }
NI void set(int* p, int v) { *p = v; }

// p0 to p7 could take the slots of k0 to k7
static int reused_slot(void) {
	int k0 = use(1), k1 = use(1), k2 = use(1), k3 = use(1), k4 = use(1), k5 = use(1), k6 = use(1), k7 = use(1);
	if(setjmp(env)) return k0 + k1 + k2 + k3 + k4 + k5 + k6 + k7;
	int p0 = use(2), p1 = use(2), p2 = use(2), p3 = use(2), p4 = use(2), p5 = use(2), p6 = use(2), p7 = use(2);
	use(p0), use(p1), use(p2), use(p3), use(p4), use(p5), use(p6), use(p7);
	longjmp(env, 1);
}

// the caller has no setjmp but its values must stay too
NI int inlined(void) {
	int k0 = use(1), k1 = use(1), k2 = use(1), k3 = use(1), k4 = use(1), k5 = use(1), k6 = use(1), k7 = use(1);
	return reused_slot() + k0 + k1 + k2 + k3 + k4 + k5 + k6 + k7;
}

// the second turn computes value again, saved still has the first one
NI int later_turn(void) {
	int saved = 0;
	for(int i = 0; i < 2; i++) {
		int value = use(i + 5);
		if(twice(i) < 1) saved = value;
		if(setjmp(turns[i])) return saved;
	}
	longjmp(turns[0], 1);
}

// 0.5 / n overwrites the register that holds 0.5
NI double constant(double n) {
	volatile int turn = 0;
	volatile double sum = n + 0.5;
	setjmp(env);
	sum += twice(0.5 / n);
	if(turn++ == 0) longjmp(env, 1);
	return sum;
}

// the slots here hold the addresses of the arrays
NI int vla(int n) {
	int a[n], b[n], c[n], d[n], e[n], f[n], g[n], h[n];
	set(a, 1), set(b, 1), set(c, 1), set(d, 1), set(e, 1), set(f, 1), set(g, 1), set(h, 1);
	if(setjmp(env)) return *a + *b + *c + *d + *e + *f + *g + *h;
	int i[n], j[n], k[n], l[n], m[n], o[n], p[n], q[n];
	set(i, 2), set(j, 2), set(k, 2), set(l, 2), set(m, 2), set(o, 2), set(p, 2), set(q, 2);
	use(*i + *j + *k + *l + *m + *o + *p + *q);
	longjmp(env, 1);
}

NI void overwrite_and_jump(void) {
	int a = use(2), b = use(2), c = use(2), d = use(2), e = use(2);
	if(use(1) + a + b + c + d + e) __builtin_longjmp(buf, 1);
}

NI void catch_jump(void) {
	if(!__builtin_setjmp(buf)) overwrite_and_jump();
}

// the registers of the caller come back too
NI int caller(void) {
	int a = use(1), b = use(1), c = use(1), d = use(1), e = use(1);
	catch_jump();
	return a + b + c + d + e;
}

int main(void) {
	int bad = inlined() != 16;
	bad |= (later_turn() != 5) << 1;
	bad |= (caller() != 5) << 2;
	bad |= (vla(5) != 8) << 3;
	return bad | (constant(4) != 5) << 4;
}
