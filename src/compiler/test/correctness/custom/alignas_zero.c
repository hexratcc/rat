// expect: 10
// _Alignas(0) has no effect
struct S {
	char x;
	_Alignas(0) char y;
	_Alignas(0) _Alignas(8) char z;
};
_Alignas(0) static int g = 1;
int main(void) {
	_Alignas(0) int l = 0;
	return (int)__builtin_offsetof(struct S, y) + (int)__builtin_offsetof(struct S, z) + g + l;
}
