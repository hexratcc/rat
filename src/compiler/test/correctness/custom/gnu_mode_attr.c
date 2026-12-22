// expect: 0
// mode resizes an integer type, before or after the name, on an enum too
typedef unsigned int __attribute__((mode(QI))) u8;
typedef int s16 __attribute__((__mode__(__HI__)));
typedef unsigned long u32 __attribute__((mode(SI)));
typedef int word __attribute__((mode(word)));
typedef enum { A, B, C } E;

struct S {
	E __attribute__((mode(byte))) a, b;
};

int main(void) {
	u8 x = 255;
	s16 y = 32767;
	u32 z = 0xffffffff;
	struct S s = {B, C};
	++x;
	++y;
	++z;
	if(sizeof(u8) != 1 || sizeof(s16) != 2 || sizeof(u32) != 4 || sizeof(word) != 8) return 1;
	if(x != 0 || y != -32768 || z != 0) return 2;
	return sizeof(struct S) != 2 || s.b != C;
}
