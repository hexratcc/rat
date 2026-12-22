// expect: 10
enum global_array_values { global_array_first = 1, global_array_second = 2 };
static int global_values[2] = {global_array_first, global_array_second};
int static_enum_array_sum(void)
{
    enum static_array_values { static_array_first = 2, static_array_second = 5 };
    static int values[3] = {
        [static_array_first - 2] = static_array_first,
        [static_array_second - 3] = static_array_second
    };
    return values[0] + values[1] + values[2];
}
int main(void) { return static_enum_array_sum() + global_values[0] + global_values[1]; }
