// expect: 0
// ?: between address constants is an extension that gcc takes too
static int f(void) { return 7; }
static int g(void) { return 8; }
static int x;

static int (*const table[])(void) = {1 ? f : g, 0 ? f : g, sizeof(char) == 1 ? f : 0};
static int* pick = 2.0 > 1.0 ? &x : 0;

int main(void) {
	return table[0]() != 7 || table[1]() != 8 || table[2] != f || pick != &x;
}
