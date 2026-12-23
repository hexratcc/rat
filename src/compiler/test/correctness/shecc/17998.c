// expect: 12
struct global_row_size_record { int values[2][3]; };
static struct global_row_size_record global_row_size_object;
static int global_member_row_size = sizeof global_row_size_object.values[1];
int main(void) { return global_member_row_size; }
