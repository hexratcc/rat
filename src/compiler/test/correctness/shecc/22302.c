// expect: 4
struct sizeof_singleton_inner { int values[1]; };
struct sizeof_singleton_holder { struct sizeof_singleton_inner rows[2][1]; };
int main(void) {
    struct sizeof_singleton_holder value;
    int index = 0;
    return sizeof(value.rows[index++][0].values) + index;
}
