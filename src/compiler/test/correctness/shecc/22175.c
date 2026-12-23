// expect: 12
struct sizeof_ig_global_inner { int values[2][3]; };
struct sizeof_ig_global_holder { struct sizeof_ig_global_inner *rows[2]; };
static struct sizeof_ig_global_holder sizeof_ig_global_value;
static int sizeof_ig_global_row =
    sizeof((*(sizeof_ig_global_value.rows[1])).values[1]);
int main(void) { return sizeof_ig_global_row; }
