// expect: 12
struct sizeof_postfix_pointer_inner { int values[2][3]; };
struct sizeof_postfix_pointer_holder { struct sizeof_postfix_pointer_inner *rows[2]; };
static struct sizeof_postfix_pointer_inner sizeof_postfix_pointer_inner_value;
static struct sizeof_postfix_pointer_holder sizeof_postfix_pointer_value =
    { &sizeof_postfix_pointer_inner_value };
static int sizeof_postfix_pointer_row =
    sizeof(sizeof_postfix_pointer_value.rows[0]->values[1]);
int main(void) { return sizeof_postfix_pointer_row; }
