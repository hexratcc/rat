// expect: 12
enum static_enum_entries { static_enum_first = 3, static_enum_second = 4 };
int static_enum_array_sum(void)
{
    static enum static_enum_entries entries[3] = {
        static_enum_first, static_enum_second, static_enum_first + 2
    };
    return entries[0] + entries[1] + entries[2];
}
int main(void) { return static_enum_array_sum(); }
