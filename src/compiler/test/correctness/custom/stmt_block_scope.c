// expect: 0
// a selection or loop statement is a block, so is its body

int main(void) {
	enum { A = 5 };
	struct t {
		char a;
	};
	int b = 0;
	int d = 1;
	if(sizeof(enum { A = 7 }) + sizeof(struct t { int a[2]; }))
		;
	if(A != 5 || sizeof(struct t) != 1)
		return 1;
	if(b)
		;
	else
		(void)sizeof(struct t { int a[3]; });
	if(sizeof(struct t) != 1)
		return 2;
	while((b = sizeof(struct t)), d)
		d -= sizeof(struct t { int a[4]; }) != 0;
	if(b != 1)
		return 3;
	do
		(void)sizeof(struct t { int a[5]; });
	while((b = sizeof(struct t)), 0);
	if(b != 1)
		return 4;
	switch(sizeof(struct t { int a[6]; }))
	default:
		(void)sizeof(struct t { int a[7]; });
	return sizeof(struct t) == 1 ? 0 : 5;
}
