// expect: 4
struct global_element_size_record { int values[2]; };
static struct global_element_size_record global_element_size_object;
static int global_member_element_size = sizeof global_element_size_object.values[1];
int main(void) { return global_member_element_size; }
