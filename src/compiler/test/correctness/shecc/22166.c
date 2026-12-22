// expect: 12
struct sizeof_inner_group_inner { int values[2][3]; };
struct sizeof_inner_group_holder { struct sizeof_inner_group_inner *rows[2]; };
int main(void) {
    struct sizeof_inner_group_holder value;
    int index = 0;
    return sizeof((*(value.rows[index++])).values[index++]) + index;
}
