// expect: 0
// just above an f32 halfway point, an f64 step would round it to the tie

volatile unsigned long long above_tie = 0x8234508000000001ull;

int main(void) {
	if((float)above_tie != 0x1.0468a2p+63f)
		return 1;
	if((double)above_tie != 0x1.0468a1p+63)
		return 2;
	return 0;
}
