// expect: 12
static int global_deep_group_items[3];
static int global_deep_group_array_size = sizeof((((global_deep_group_items))));
int main(void) { return global_deep_group_array_size; }
