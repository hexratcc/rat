// expect: 12
// a newline in a comment does not end the directive
# /*
*/ define FOO 10 /*
*/ + 2
int main(void) { return FOO; }
