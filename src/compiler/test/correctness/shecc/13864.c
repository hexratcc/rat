// expect: 80
struct outer {
    struct inner { int a; char c; } in;
    union { short s; struct { char x, y, z; } t; } u;
    struct { int x; } pts[3], *first;
    int b;
} file_outer;
struct { struct { int a; } in; int b; } untagged_file;
union { struct { int lo, hi; } pair; int raw[2]; } file_union;
typedef struct { struct { int x, y; } p[2]; union { int i; char c[5]; } u; } nested_t;
int main(void) {
    struct inner reused;
    nested_t t;
    struct { struct { int a; } in; int b; } n;
    struct block_outer { struct block_inner { char q; } arr[4]; } bo;
    struct block_inner bi;
    typedef struct { union { int v; } u[2]; } block_t;
    block_t bt;
    file_outer.in.a = 1;
    file_outer.u.t.z = 2;
    file_outer.pts[2].x = 3;
    file_outer.first = file_outer.pts;
    reused.c = 4;
    untagged_file.in.a = 5;
    file_union.pair.hi = 6;
    t.p[1].y = 7;
    t.u.c[4] = 8;
    n.in.a = 9;
    bo.arr[3].q = 10;
    bi.q = 11;
    bt.u[1].v = 12;
    return file_outer.in.a + file_outer.u.t.z + file_outer.first[2].x +
           reused.c + untagged_file.in.a + file_union.raw[1] + t.p[1].y +
           t.u.c[4] + n.in.a + bo.arr[3].q + bi.q + bt.u[1].v +
           (sizeof(nested_t) == 4 * sizeof(int) + 8) + (sizeof(bo) == 4);
}
