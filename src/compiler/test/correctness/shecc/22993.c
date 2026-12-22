// expect: 0
enum representation_state { representation_low = -3, representation_high = 7 };
struct enum_representation_record {
    char first;
    enum representation_state state;
    char last;
};
union enum_representation_union {
    enum representation_state state;
    int integer;
};
enum representation_state pass_representation(int a, int b, int c, int d,
                                                int e, int f,
                                                enum representation_state state)
{
    return (enum representation_state) (state + a - b + c - d + e - f);
}
enum representation_state return_negative_representation(void)
{
    return representation_low;
}
int main(void)
{
    enum representation_state values[2] = {
        representation_low, representation_high
    };
    struct enum_representation_record record = { 0, representation_high, 0 };
    union enum_representation_union value = { representation_low };
    return sizeof(enum representation_state) != sizeof(int) ||
           sizeof values != 2 * sizeof(int) ||
           /* Current shecc ABI: int fields align to four bytes. */
           sizeof record != 12 || sizeof value != sizeof(int) ||
           (int) values[0] != -3 || value.integer != -3 ||
           (int) return_negative_representation() != -3 ||
           pass_representation(1, 2, 3, 4, 5, 6, record.state) != 4;
}
