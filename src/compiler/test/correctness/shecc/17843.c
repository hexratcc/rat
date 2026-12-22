// expect: 8
struct global_size_record { char tag; int values[2]; };
static struct global_size_record global_size_object;
static int global_member_array_size = sizeof global_size_object.values;
int main(void) { return global_member_array_size; }
