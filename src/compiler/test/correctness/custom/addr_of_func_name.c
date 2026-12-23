// expect: 0
// __func__ and string literals are arrays with an address
int main(void) {
	const char(*name)[5] = &__func__;
	char(*str)[4] = &"abc";
	return (*name)[0] != 'm' || sizeof *name != 5 || (*str)[2] != 'c';
}
