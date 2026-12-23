// expect: 0
int function_designator_equality(void) { return 1; }
int main(void) { return function_designator_equality == 0 ? 1 : 0; }
