// expect: 12
typedef struct { int values[2][3]; } sizeof_pointer_alias_inner;
typedef sizeof_pointer_alias_inner *sizeof_pointer_alias;
struct sizeof_pointer_alias_holder { sizeof_pointer_alias rows[2]; };
int main(void) {
    struct sizeof_pointer_alias_holder value;
    return sizeof(value.rows[1]->values[1]);
}
