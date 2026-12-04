// expect: 4295
// A braced wide string fills a wchar_t array.
typedef int wchar_t;
wchar_t g1[4] = { L"ab" };
wchar_t g2[] = { L"abc" };
int main(void) {
	wchar_t l[2][3] = { { L"ab" }, L"cd" };
	return g1[1] + g1[2] + (int)(sizeof g2 / sizeof g2[0]) * 1000 + l[0][1] + l[1][0];
}
