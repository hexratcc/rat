// expect: 4
int qualified_parameter(const int value);
int qualified_parameter(int value) { return value; }
int main(void) { return qualified_parameter(4); }
