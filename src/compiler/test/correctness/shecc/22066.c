// expect: 12
struct sizeof_postfix_inner { int values[2][3]; };
struct sizeof_postfix_holder { struct sizeof_postfix_inner rows[2]; };
static struct sizeof_postfix_holder sizeof_postfix_value;
static int sizeof_postfix_row = sizeof(sizeof_postfix_value.rows[1].values[1]);
int main(void) { return sizeof_postfix_row; }
