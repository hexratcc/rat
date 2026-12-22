// expect: 12
struct sizeof_deref_global_inner { int values[2][3]; };
struct sizeof_deref_global_holder { struct sizeof_deref_global_inner *rows[2]; };
static struct sizeof_deref_global_holder sizeof_deref_global_value;
static int sizeof_deref_global_row =
    sizeof((*sizeof_deref_global_value.rows[1]).values[1]);
int main(void) { return sizeof_deref_global_row; }
