// expect: 12
static int global_nested_group_items[3];
static int global_nested_group_array_size = sizeof(((global_nested_group_items)));
int main(void) { return global_nested_group_array_size; }
