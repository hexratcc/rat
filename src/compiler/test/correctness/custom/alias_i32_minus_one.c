// expect: 2
// an i32 -1 may stay 4294967295. a[argc - 1] and a[argc + -1] are one element
int a[4];

int main(int argc, char** argv) {
	(void)argv;
	a[argc - 1] = 1;
	a[argc + (int)0xFFFFFFFF] = 2;
	return a[argc - 1];
}
