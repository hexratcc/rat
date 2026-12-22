// expect: 12
struct sizeof_double_pointer_inner { int values[2][3]; };
struct sizeof_double_pointer_holder { struct sizeof_double_pointer_inner **rows[2]; };
int main(void) {
    struct sizeof_double_pointer_holder value;
    return sizeof((**value.rows[1]).values[1]);
}
