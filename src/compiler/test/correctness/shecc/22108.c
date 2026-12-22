// expect: 12
struct sizeof_deref_inner { int values[2][3]; };
struct sizeof_deref_holder { struct sizeof_deref_inner *rows[2]; };
int main(void) {
    struct sizeof_deref_holder value;
    return sizeof((*value.rows[1]).values[1]);
}
