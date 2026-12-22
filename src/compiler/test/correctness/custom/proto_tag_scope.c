// expect: 0
// a tag in a prototype ends with it, in a definition it reaches the body

static int pairSize(struct pair { int a, b; } *p) {
	(void)p;
	return sizeof(struct pair);
}

static int scaled(enum { SCALE = 3 } e) {
	return SCALE * e;
}

static int boundSize(int a[sizeof(struct inBound { char c[5]; })]) {
	(void)a;
	return sizeof(struct inBound);
}

struct pair {
	char c;
};

int main(void) {
	struct S {
		char a[9];
	};
	{
		void proto(struct S { char a[7]; } *);
		if(sizeof(struct S) != 9)
			return 1;
	}
	if(pairSize(0) != 8 || sizeof(struct pair) != 1)
		return 2;
	if(boundSize(0) != 5)
		return 3;
	return scaled(2) == 6 ? 0 : 4;
}
