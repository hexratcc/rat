// expect: 14
void block_union_owner(void) { union scoped_tag { int value; } u; u.value = 1; }
struct scoped_tag { int field; };
struct shadowed_tag { int a; int b; };
int shadowing_function(void) {
    struct shadowed_tag { char c; } local;
    local.c = 5;
    return local.c + sizeof(local);
}
int main(void) {
    struct scoped_tag s;
    struct shadowed_tag t;
    s.field = 3;
    t.b = 2;
    block_union_owner();
    return s.field + shadowing_function() + t.b - 3 + sizeof(t) - 2;
}
