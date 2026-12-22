// expect: 42
#define \U0001f600 40
typedef int \u03b1;
\u03b1 value\u00e9 = \U0001f600;
int main(void) { return value\u00e9 + 2; }
