// expect: 4
enum global_size_enum { global_size_value };
static int global_enumerator_size = sizeof global_size_value;
int main(void) { return global_enumerator_size; }
