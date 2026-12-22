// expect: 4
static int nested_expression_size = sizeof((1 + 2));
int main(void) { return nested_expression_size; }
