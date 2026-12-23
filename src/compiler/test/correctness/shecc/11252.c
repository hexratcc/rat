// expect: 2
typedef int *int_pointer;
int increment(int_pointer restrict pointer) { *pointer += 1; return *pointer; }
int main(void) { int value = 1; return increment(&value); }
