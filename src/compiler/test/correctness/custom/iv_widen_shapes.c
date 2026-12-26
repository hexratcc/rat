// expect: 0
// counted loops strengthreduce widens, next to ones it must leave alone
// output:
//| 4294967295
//| 64424509320
//| 0
//| 4294967301
//| 12884902182
//| 17179869310
//| 83999999900
//| 4294967280
//| 4000000000
//| -1
//| -1
//| 8589934587
//| -13
//| -8589934581
//| 10737484605
//| 40128
//| 0
//| 84
//| 75
//| -10737418202
//| 964625
//| 964625
//| 895429
//| 61596420
//| 176274
//| 65000
//| 419092
//| -128
//| 1412
//| 898
//| 1408827385
//| -3
//| 72612
//| 34359738395
//| 0
//| 9223372043297226748
//| 107374182370
//| 964625
//| 0
//| 4294967345
//| 4294967290
//| 7086488346363961573
#include <limits.h>
#include <stdio.h>
#define NI __attribute__((noinline))
static unsigned long h;
static void mix(unsigned long v) { h = h * 1000003u ^ v; }
int a[4096];

NI unsigned u32_ret(unsigned s, unsigned n) {
	unsigned i;
	for(i = s; i < n; i++) mix((unsigned long)i);
	return i;
}
NI unsigned long u32_after(unsigned s, unsigned n) {
	unsigned i;
	unsigned long t = 0;
	for(i = s; i < n; i++) t += (unsigned long)(i + 1);
	return t + (unsigned long)(i + 1);
}
NI unsigned long u32_minus(unsigned s, unsigned n) {
	unsigned long t = 0;
	for(unsigned i = s; i < n; i++) t += (unsigned long)(i - 1);
	return t;
}
NI unsigned long u32_step2(unsigned s, unsigned n) {
	int g = 0;
	unsigned long t = 0;
	for(unsigned i = s; i < n; i += 2) {
		t += (unsigned long)i;
		if(++g > 20) break;
	}
	return t;
}
NI unsigned long u32_le(unsigned s, unsigned n) {
	int g = 0;
	unsigned long t = 0;
	for(unsigned i = s; i <= n; i++) {
		t += (unsigned long)i;
		if(++g > 20) break;
	}
	return t;
}
NI unsigned long u32_const(unsigned s) {
	unsigned long t = 0;
	unsigned i;
	for(i = s; i < 4000000000u; i++) t += (unsigned long)(i + 3) + (unsigned long)(i - 2);
	return t + i;
}
NI long s32_ret(int s, int n) {
	int i;
	for(i = s; i < n; i++) mix((long)i);
	return (long)i * 3 + (long)(i - 1);
}
NI long s32_le(int s, int n) {
	long t = 0;
	for(int i = s; i <= n; i++) t += (long)(i - 2) + a[(i & 1023) + 2];
	return t;
}
NI long s32_ifcont(int s, int n) {
	long t = 0;
	for(int i = s; i < n; i++) {
		if(i & 1) continue;
		if(i % 3)
			t += (long)i;
		else
			t -= (long)(i + 1);
	}
	return t;
}
NI long s32_break(int s, int n) {
	long t = 0;
	int i;
	for(i = s; i < n; i++) {
		if(i == 37) break;
		t += (long)(i + 2);
	}
	return t + i;
}
NI long s32_step3(int s, int n) {
	long t = 0;
	int i;
	for(i = s; i < n; i += 3) t += (long)(i + 2);
	return t + i;
}
NI unsigned long u8_256(void) {
	int g = 0;
	unsigned long t = 0;
	unsigned char i;
	for(i = 0; i < 256; i++) {
		t += a[i] + i;
		if(++g > 600) break;
	}
	return t + i;
}
NI unsigned long u8_int(int n) {
	int g = 0;
	unsigned long t = 0;
	unsigned char i;
	for(i = 0; i < n; i++) {
		t += a[i] + i;
		if(++g > 600) break;
	}
	return t + i;
}
NI unsigned long u8_u16(unsigned short m) {
	int g = 0;
	unsigned long t = 0;
	unsigned char i;
	for(i = 0; i < m; i++) {
		t += a[i];
		if(++g > 600) break;
	}
	return t + i;
}
NI unsigned long u16_to(unsigned short m) {
	unsigned long t = 0;
	unsigned short i;
	for(i = 65000; i < m; i++) t += (unsigned long)i + a[i & 4095];
	return t + i;
}
NI long s8_to(signed char m) {
	long t = 0;
	signed char i;
	for(i = -128; i < m; i++) t += (long)i + a[i + 128];
	return t + i;
}
NI long s8_wrap(void) {
	int g = 0;
	long t = 0;
	signed char i;
	for(i = 100; i < 200; i++) {
		t += (long)i;
		if(++g > 300) break;
	}
	return t + i;
}
NI long s16_to(short m) {
	long t = 0;
	short i;
	for(i = -3; i < m; i++) t += (long)i + a[(i + 3) & 4095];
	return t + i;
}

NI unsigned long sw_body(unsigned s, unsigned n) {
	unsigned long t = 0;
	unsigned i;
	for(i = s; i < n; i++) {
		switch(i & 3) {
		case 0: t += (unsigned long)(i + 1); break;
		case 1: continue;
		case 2: t ^= (unsigned long)i; break;
		default: t -= a[i & 1023];
		}
		t += (unsigned long)(i + 1);
	}
	return t + (unsigned long)(i + 1);
}
NI unsigned long find_u(unsigned s, unsigned n) {
	unsigned i = s;
	while(i < n) {
		if(a[i & 4095] == 5 + 13 * 40) break;
		i++;
	}
	return (unsigned long)(i + 1);
}
NI unsigned long u32_latch_both(unsigned s, unsigned n) {
	unsigned long t = 0;
	unsigned i = s;
	int g = 0;
	while(1) {
		if(i < n)
			t += (unsigned long)(i + 1);
		else if(++g > 3)
			break;
		i++;
	}
	return t + i;
}
NI unsigned long mixed_ext(int s, int n) {
	unsigned long t = 0;
	for(int i = s; i < n; i++) t += (unsigned long)(unsigned)i * 5 + (unsigned long)(long)i;
	return t;
}
NI unsigned long u8_ult_sext(signed char n) {
	unsigned long t = 0;
	int g = 0;
	unsigned char i;
	for(i = 0; i < (unsigned)n; i++) {
		t += a[i] + (unsigned long)i;
		if(++g > 600) break;
	}
	return t + i;
}
NI unsigned long u32_from_max(void) {
	unsigned long t = 0;
	unsigned i;
	for(i = 4294967295u; i < 10; i++) t += a[i & 1023] + (unsigned long)i;
	return t + (unsigned long)(i + 1);
}
NI unsigned long u32_down(unsigned s, unsigned n) {
	unsigned long t = 0;
	unsigned i;
	int g = 0;
	for(i = s; i < n; i--) {
		t += a[i & 1023];
		if(++g > 50) break;
	}
	return t + (unsigned long)i;
}
NI long mixed_nsw(int s, int n) {
	long t = 0;
	int i;
	for(i = s; i < n; i++) t += (long)(i + 1);
	return t + (long)(int)((unsigned)i + 1u);
}
int main(void) {
	for(int i = 0; i < 4096; i++) a[i] = i * 13 - 7;
	printf("%ld\n", (long)u32_ret(0xFFFFFFF0u, UINT_MAX));
	printf("%ld\n", (long)u32_after(0xFFFFFFF0u, UINT_MAX));
	printf("%ld\n", (long)u32_after(UINT_MAX, 3));
	printf("%ld\n", (long)u32_minus(0, 5));
	printf("%ld\n", (long)u32_step2(UINT_MAX - 5, UINT_MAX));
	printf("%ld\n", (long)u32_le(UINT_MAX - 3, UINT_MAX));
	printf("%ld\n", (long)u32_const(3999999990u));
	printf("%ld\n", (long)u32_const(0xFFFFFFF0u));
	printf("%ld\n", (long)u32_const(4000000000u));
	printf("%ld\n", (long)s32_ret(0, 0));
	printf("%ld\n", (long)s32_ret(0, -5));
	printf("%ld\n", (long)s32_ret(INT_MAX - 5, INT_MAX));
	printf("%ld\n", (long)s32_ret(-10, -3));
	printf("%ld\n", (long)s32_ret(INT_MIN, INT_MIN + 3));
	printf("%ld\n", (long)s32_le(INT_MAX - 5, INT_MAX - 1));
	printf("%ld\n", (long)s32_le(-3, 4));
	printf("%ld\n", (long)s32_le(5, 2));
	printf("%ld\n", (long)s32_ifcont(-7, 30));
	printf("%ld\n", (long)s32_break(-3, 10));
	printf("%ld\n", (long)s32_step3(INT_MIN, INT_MIN + 10));
	printf("%ld\n", (long)u8_256());
	printf("%ld\n", (long)u8_int(300));
	printf("%ld\n", (long)u8_u16(300));
	printf("%ld\n", (long)u16_to(65535));
	printf("%ld\n", (long)u16_to(65001));
	printf("%ld\n", (long)u16_to(3));
	printf("%ld\n", (long)s8_to(127));
	printf("%ld\n", (long)s8_to(-128));
	printf("%ld\n", (long)s8_to(-100));
	printf("%ld\n", (long)s8_wrap());
	printf("%ld\n", (long)s16_to(32767));
	printf("%ld\n", (long)s16_to(-3));
	printf("%ld\n", (long)s16_to(100));
	printf("%lu\n", sw_body(UINT_MAX - 9, UINT_MAX));
	printf("%lu\n", find_u(UINT_MAX - 2, UINT_MAX));
	printf("%lu\n", u32_latch_both(UINT_MAX - 2, UINT_MAX));
	printf("%lu\n", mixed_ext(-5, 5));
	printf("%lu\n", u8_ult_sext(-1));
	printf("%lu\n", u32_from_max());
	printf("%lu\n", u32_down(3, 10));
	printf("%ld\n", mixed_nsw(INT_MAX - 3, INT_MAX));
	printf("%ld\n", (long)h);
	return 0;
}
