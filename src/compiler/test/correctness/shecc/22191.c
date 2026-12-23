// expect: 12
struct sizeof_walker_inner { int values[2][3]; };
struct sizeof_walker_holder { struct sizeof_walker_inner *rows[2]; };
int main(void) {
    struct sizeof_walker_holder value;
    int index = 0;
    return sizeof((value.rows)[index++]->values[index++]) + index;
}
