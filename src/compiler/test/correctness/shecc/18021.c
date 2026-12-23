// expect: 4
static int folded_expression_size = sizeof(1 + 2 * 3);
int main(void) { return folded_expression_size; }
