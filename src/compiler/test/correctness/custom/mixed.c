// expect: 14
// << binds looser than + and -, so this is (1 + 2*3 - 4/2 + 5%3) << 1 = 7 << 1 = 14.
int main(void) {
	return 1 + 2 * 3 - 4 / 2 + 5 % 3 << 1;
}
