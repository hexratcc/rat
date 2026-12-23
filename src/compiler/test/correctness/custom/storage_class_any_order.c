// expect: 15
// a storage class may follow the other declaration specifiers
struct S {
	int a;
} static gs = {1};
const char typedef *str;
int typedef T;
T static gt = 2;
int main(void) {
	T typedef U;
	U u = 4;
	struct { int b; } static r = {8};
	str s = "ab";
	return gs.a + gt + u + r.b + (s[1] - 'b');
}
