// expect: 0
// char16_t and char32_t are unsigned, wchar_t is int
int main(void) {
	if(sizeof(u'a') != 2)
		return 1;
	if(U'a' - U'b' < 0)
		return 2;
	if(u"\u9000"[0] != 0x9000)
		return 3;
	if((long long)U"\xffffffff"[0] != 0xffffffffLL)
		return 4;
	if(L'\xffffffff' > 0 || L"\xffffffff"[0] > 0)
		return 5;
#if u'a' - u'b' < 0 || U'a' - U'b' < 0 || L'a' - L'b' > 0
	return 6;
#endif
	return 0;
}
