// expect: 12
typedef struct { int values[2][3]; } sizeof_walker_alias_inner;
typedef sizeof_walker_alias_inner *sizeof_walker_alias;
struct sizeof_walker_alias_holder { sizeof_walker_alias rows[2]; };
int main(void) {
    struct sizeof_walker_alias_holder value;
    return sizeof((*value.rows[1]).values[1]);
}
