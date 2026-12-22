// expect: 0
// a static initializer may compare floats, the fold rounds once
static int eq = 1.0 == 0.0;
static int lt = -1.0 < 0;
static int pick = 1.0 > 0.0f ? 1 : 2;
static int rounded = 9007199254740993LL == 9007199254740992.0;
static double difference = 9007199254740993LL - 9007199254740992.0;
static double product = (9007199254740992.0 - 1.0) * 16777217;

int main(void) {
	return eq != 0 || lt != 1 || pick != 1 || rounded != 1 || difference != 0 || product != 0x1.000000fffffffp+77;
}
