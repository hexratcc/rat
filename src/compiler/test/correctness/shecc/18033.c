// expect: 11
static int string_expression_size =
    sizeof "abc" + sizeof "a" "bc" + sizeof "\0x";
int main(void) { return string_expression_size; }
