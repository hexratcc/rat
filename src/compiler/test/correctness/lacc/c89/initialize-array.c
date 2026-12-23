// expect: 11
// output:
//| foo[0][0] = 1
//| foo[0][1] = 2
//| foo[0][2] = 0
//| foo[1][0] = 3
//| foo[1][1] = 4
//| foo[1][2] = 5
//| bar[0][0] = 1
//| bar[0][1] = 2
//| bar[1][0] = 3
//| bar[1][1] = 4
//| bar[2][0] = 5
//| bar[2][1] = 6
//| baz[0] = {{1, 0, 0}, 0}
//| baz[1] = {{2, 7, 4}, 4}
//| pc = {{31, 2, 3, 4}}
//| obj = {{1, 2, 3, 0}, 0}, size = 8
//| s6[0]: {{1, 1, 1, 1}, 5}
//| s6[1]: {{6, 6, 6, 6}, 0}
//| 1, 2, 3, 5
int printf(const char *, ...);

int foo[2][3] = {{1, 2,}, 3, 4, 5};

long bar[3][2] = {{1, 2}, {3, 4,}, {5, 6}};

struct {
	int a[3], b;
} baz[] = {{{1}}, {{2, 7, 4}, 4,}};

struct {
	unsigned char e[4];
} pc = {{31, 2, 3, 4,}};

struct {
	char v[4];
	int k;
} obj = {1, 2, 3,};

struct {
	long a[4];
	long b;
} s6[] = { 1, 2, 3, -1L, 5, 6, };

void verify(void) {
	int i, j;
	for (i = 0; i < 2; ++i)
		for (j = 0; j < 3; ++j)
			printf("foo[%d][%d] = %d\n", i, j, foo[i][j]);
	for (i = 0; i < 3; ++i)
		for (j = 0; j < 2; ++j)
			printf("bar[%d][%d] = %ld\n", i, j, bar[i][j]);
	for (i = 0; i < 2; ++i)
		printf("baz[%d] = {{%d, %d, %d}, %d}\n",
			i, baz[i].a[0], baz[i].a[1], baz[i].a[2], baz[i].b);
	printf("pc = {{%d, %d, %d, %d}}\n", pc.e[0], pc.e[1], pc.e[2], pc.e[3]);
	printf("obj = {{%d, %d, %d, %d}, %d}, size = %lu\n",
		obj.v[0], obj.v[1], obj.v[2], obj.v[3], obj.k, sizeof(obj));
	for (i = 0; i < 2; ++i) {
		printf("s6[%d]: {{%ld, %ld, %ld, %ld}, %ld}\n", i,
			s6[i].a[0], s6[i].a[0], s6[i].a[0], s6[i].a[0], s6[i].b);
	}
}

int arr[] = {1, 2, 3, 4, 5};
int *a = arr,
    *b = &arr[1],
    *c = arr + 2,
    *d = ((int *)&arr[2]) + 2;

int main(void) {
	verify();
	return printf("%d, %d, %d, %d\n", *a, *b, *c, *d);
}
