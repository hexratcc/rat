// expect: 6
// A static local keeps its value across calls and is initialized once.
int next(void) {
	static int counter = 0;
	counter = counter + 1;
	return counter;
}
int main(void) {
	return next() + next() + next();
}
