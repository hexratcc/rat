// expect: 0
// an initializer completes the array type, so sizeof is an integer constant
struct pair {
	int a, b;
};

extern int copies[];
static const unsigned short algs[] = {1, 2, 3};
static const char name[] = "name";
static int marks[] = {[1 ... 3] = 1, 0, [2] = 2};
static struct pair pairs[] = {{1, 2}, {3, 4}};
static struct pair elided[] = {1, 2, 3, 4, 5};
int copies[sizeof algs / sizeof algs[0]];

enum { Algs = sizeof algs / sizeof algs[0], Marks = sizeof marks / sizeof marks[0] };
_Static_assert(sizeof name == 5, "string");
_Static_assert(sizeof pairs == 2 * sizeof(struct pair), "braced");

int main(void) {
	const int local[] = {7, 8};
	_Static_assert(sizeof local == 2 * sizeof(int), "local");
	return Algs != 3 || Marks != 5 || sizeof elided != 3 * sizeof(struct pair) || sizeof copies != 3 * sizeof(int);
}
