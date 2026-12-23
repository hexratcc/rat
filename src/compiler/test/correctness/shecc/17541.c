// expect: 4
static int global_sizeof_condition;
static int global_sizeof_conditional =
    sizeof(global_sizeof_condition ? 1 : 2);
int main(void) { return global_sizeof_conditional; }
