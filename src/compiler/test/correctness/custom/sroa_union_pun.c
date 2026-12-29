// expect: 0
// a union member read as another type of the same width is a bitcast in a register after sroa
union FloatBits {
	float f;
	int i;
	unsigned u;
};
union DoubleBits {
	double d;
	long l;
};
union PtrBits {
	int* p;
	long l;
};

__attribute__((noinline)) float bitsFloat(unsigned u) {
	union FloatBits x;
	x.u = u;
	return x.f;
}

__attribute__((noinline)) long doubleBits(double d) {
	union DoubleBits x;
	x.d = d;
	return x.l;
}

__attribute__((noinline)) double bitsDouble(long l) {
	union DoubleBits x;
	x.l = l;
	return x.d;
}

__attribute__((noinline)) int* ptrRoundTrip(int* p) {
	union PtrBits x;
	x.p = p;
	long l = x.l;
	x.l = l;
	return x.p;
}

// movd zero-extends, the sign extension comes after
__attribute__((noinline)) long signedBits(float f) {
	union FloatBits x;
	x.f = f;
	return x.i;
}

__attribute__((noinline)) unsigned long unsignedBits(float f) {
	union FloatBits x;
	x.f = f;
	return x.u;
}

// the union lives across the loop, stored as a float and read as bits
__attribute__((noinline)) long loopBits(float f, int n) {
	union FloatBits x;
	x.f = f;
	long acc = 0;
	for(int i = 0; i < n; i++) {
		acc += x.i;
		x.f = x.f * 2.0f;
	}
	return acc + x.i;
}

int g;

int main(void) {
	if(bitsFloat(0x40490fdbu) != 3.14159274f) return 1;
	if(doubleBits(-2.0) != (long)0xc000000000000000ul) return 2;
	if(bitsDouble(0x3ff8000000000000l) != 1.5) return 3;
	if(ptrRoundTrip(&g) != &g) return 4;
	if(signedBits(-1.0f) != -1082130432l) return 5;
	if(unsignedBits(-1.0f) != 0xbf800000ul) return 6;
	if(loopBits(-1.5f, 3) != -4261412864l) return 7;
	if(loopBits(3.0f, 0) != 0x40400000l) return 8;
	return 0;
}
