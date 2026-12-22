// expect: 18
struct outer_shadow { int a, b; };
int local_sizeof(void) {
    struct outer_shadow { char c; } l;
    l.c = 0;
    return sizeof(struct outer_shadow) + l.c;
}
int first_owner(void) { struct own_tag { int a, b; } x; x.a = 0; return sizeof(struct own_tag) + x.a; }
int second_owner(void) { struct own_tag { char c; } y; y.c = 0; return sizeof(struct own_tag) + y.c; }
int main(void) { return local_sizeof() + first_owner() + second_owner() + 8; }
