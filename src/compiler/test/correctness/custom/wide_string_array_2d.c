// expect: 199
// Wide strings fill the rows of a brace-less 2D wchar_t array.
int g[2][4] = { L"ab", L"cd" };
int main(void) {
	int l[2][4] = { L"ab", L"cd" };
	return g[1][0] + l[1][1];
}
