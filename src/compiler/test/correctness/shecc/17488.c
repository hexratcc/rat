// expect: 8
static int global_expression_size = sizeof 1 + sizeof 'A';
int main(void) { return global_expression_size; }
