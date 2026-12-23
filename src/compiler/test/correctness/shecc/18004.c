// expect: 8
struct global_size_inner { int values[2]; };
struct global_size_outer { char tag; struct global_size_inner inner; };
static struct global_size_outer global_nested_size_object;
static int global_nested_member_array_size =
    sizeof global_nested_size_object.inner.values;
int main(void) { return global_nested_member_array_size; }
