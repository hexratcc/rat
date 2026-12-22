// expect: 4
static int global_sizeof_function(void);
static int global_sizeof_call = sizeof(global_sizeof_function());
int main(void) { return global_sizeof_call; }
