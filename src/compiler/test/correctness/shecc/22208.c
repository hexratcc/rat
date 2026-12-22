// expect: 13
struct sizeof_wgb_inner { int values[2][3]; };
struct sizeof_wgb_holder { struct sizeof_wgb_inner rows[2]; };
static struct sizeof_wgb_holder sizeof_wgb_value;
static int sizeof_wgb_row =
    sizeof sizeof_wgb_value.rows[1].values[1] + 1;
int main(void) { return sizeof_wgb_row; }
