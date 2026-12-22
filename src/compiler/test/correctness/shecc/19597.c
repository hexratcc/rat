// expect: 11
struct global_array_element { int value; };
static struct global_array_element global_elements[] = {{3}, {11}};
int *array_element_value = &global_elements[1].value;
int main(void) { return *array_element_value; }
