// expect: 0
// DFE removes a chain of static functions that main never calls
static int leaf(int a) { return a + 1; }
static int mid(int a) { return leaf(a) + 1; }
static int top(int a) { return mid(a) + 1; }
int main(void) {
	return 0;
}
