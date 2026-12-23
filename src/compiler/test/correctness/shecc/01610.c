// expect: 0
int global_abstract_array_size = sizeof(int[2][3]);
int main(void) { return global_abstract_array_size != 6 * sizeof(int); }
