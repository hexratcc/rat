// expect: 0
int function_designator_inequality(void) { return 1; }
int main(void) { return function_designator_inequality != 0 ? 0 : 1; }
