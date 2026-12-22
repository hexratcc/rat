// expect: 5
static int global_size = sizeof(int) + sizeof(char);
int main(void) { return global_size; }
