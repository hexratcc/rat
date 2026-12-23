// expect: 0
// *f, *&f and &"..." are address constants
int f(void) { return 7; }

int (*deref)(void) = *f;
int (*derefAddr)(void) = *&f;
int (*twice)(void) = **f;
char (*str)[] = &"Hello";

int main(void) {
	return deref() != 7 || derefAddr() != 7 || twice() != 7 || (*str)[1] != 'e';
}
