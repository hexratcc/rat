// expect: 13324
// An unnamed bitfield sizes a union by its own bits, it never aligns it.
union A { char c; int : 32; };
union B { char c; short : 16; };
union C { char c; int : 20; };
union D { int : 20; };
union E { char c; long long : 0; };
int main(void) {
	return sizeof(union A) + sizeof(union B) * 10 + sizeof(union C) * 100 + sizeof(union D) * 1000 + sizeof(union E) * 10000;
}
