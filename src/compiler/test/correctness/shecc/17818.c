// expect: 12
static int global_items[3];
static int global_array_size = sizeof global_items;
int main(void) { return global_array_size; }
