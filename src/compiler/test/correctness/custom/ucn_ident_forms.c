// expect: 0
// \u00C1, \u00c1 and \U000000C1 name one object
#define glue(x, y) x##y
#define \u00e9 4
#pragma push_macro("\u00e9")
#undef \u00e9
#pragma pop_macro("\u00e9")
int main(void) {
	int \u00C1 = 1;
	int x\U000000c1 = 2;
	int sum = \u00c1 + \U000000C1 + glue(x, \u00C1);
	return sum + \U000000E9 != 8;
}
