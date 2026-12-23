// expect: 4
static int global_grouped_string_size = sizeof(("a" "bc"));
int main(void) { return global_grouped_string_size; }
