// expect: 8
struct global_array_record { int prefix; int values[3]; };
static struct global_array_record global_array = {1, {2, 8, 3}};
int *array_member_value = &global_array.values[1];
int main(void) { return *array_member_value; }
