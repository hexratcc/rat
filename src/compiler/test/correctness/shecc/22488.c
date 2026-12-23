// expect: 0
short *constant_short_pointer;
int global_dereference_size = sizeof *constant_short_pointer;
int global_dereference_sum = sizeof *constant_short_pointer + 1;
int global_long_long_size = sizeof(1LL) + sizeof 2LL;
int string_bound[sizeof "abc"];
int grouped_string_bound[sizeof(("a" "bc"))];
int dereference_bound[sizeof *constant_short_pointer];
enum {
    string_enum = sizeof "abcd",
    grouped_string_enum = sizeof((("ab"))),
    dereference_enum = sizeof(*constant_short_pointer),
    long_long_enum = sizeof 1LL + sizeof('a')
};
int main(void)
{
    char *local_pointer = 0;
    int local_string_bound[sizeof "ab" "c"];
    int local_long_long_bound[sizeof 1LL];
    int local_dereference_bound[sizeof *local_pointer];
    switch (sizeof(long long)) {
    case sizeof "abcdef" + sizeof *local_pointer:
        break;
    default:
        return 1;
    }
    switch (sizeof(long long)) {
    case sizeof 1LL:
        break;
    default:
        return 2;
    }
    return global_dereference_size != sizeof(short) ||
           global_dereference_sum != sizeof(short) + 1 ||
           global_long_long_size != 2 * sizeof(long long) ||
           sizeof(string_bound) != 4 * sizeof(int) ||
           sizeof(grouped_string_bound) != 4 * sizeof(int) ||
           sizeof(dereference_bound) != sizeof(short) * sizeof(int) ||
           string_enum != 5 || grouped_string_enum != 3 ||
           dereference_enum != sizeof(short) ||
           long_long_enum != sizeof(long long) + sizeof(int) ||
           sizeof(local_string_bound) != 4 * sizeof(int) ||
           sizeof(local_long_long_bound) != sizeof(long long) * sizeof(int) ||
           sizeof(local_dereference_bound) != sizeof(int);
}
