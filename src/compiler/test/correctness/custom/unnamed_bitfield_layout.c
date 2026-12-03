// expect: 311513
// Unnamed bitfields pad, but they do not change the struct alignment or a union size.
struct A { char a; int : 5; char b; };
struct B { char x; int : 0; char k; };
union U { int : 5; char c; };
struct W { char h; struct { int : 0; char k; }; char n; };
int main(void) {
	int s = (int)sizeof(struct A) + (int)_Alignof(struct A) * 10;
	s += (int)sizeof(struct B) * 100 + (int)_Alignof(struct B) * 1000;
	s += (int)sizeof(union U) * 10000 + (int)sizeof(struct W) * 100000;
	return s;
}
