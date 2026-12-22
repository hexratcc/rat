// expect: 0
// the #line number is decimal even with a leading 0
#line 010
int x = __LINE__;
# 020 "line_directive_decimal.c"
int main(void) { return x != 10 || __LINE__ != 20; }
