// expect: 42
// file-scope statics are initialized, addressable and mutable like other globals. They have
// internal linkage, so the same name in another TU does not collide at link time.
static int counter = 40;
static const int step = 2;
static int table[3] = {1, 2, 3};
static int *ptr = &counter;

int bump(void) {
	*ptr = *ptr + step;
	return counter;
}

int main(void) {
	if (table[0] + table[1] + table[2] != 6)
		return 1;
	return bump();
}
