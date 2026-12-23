// expect: 64
struct P { int a, b; };
typedef struct P pair_row[2];
typedef struct { int a; } untagged_row[3], untagged_one;
typedef union { int i; char c; } union_row[2], *union_ptr;
typedef struct Q { int x; } q_grid[2][3], q_one;
typedef struct P *pair_ptr_row[2];
typedef struct P pair_alias;
typedef pair_alias alias_row[2];
pair_row global_pairs;
int second_b(pair_row row) { return row[1].b; }
int third_a(untagged_row row) { return row[2].a; }
int main(void) {
    typedef struct P local_row[4];
    typedef struct { char c; } local_untagged[5];
    pair_row pairs;
    untagged_row ur;
    untagged_one one;
    union_row un;
    union_ptr up = un;
    q_grid grid;
    q_one q;
    struct Q *qp = &grid[1][2];
    pair_ptr_row ptrs;
    alias_row aliases;
    local_row lr;
    local_untagged lu;
    pairs[1].b = 1;
    ur[2].a = 2;
    one.a = 3;
    up[1].c = 4;
    grid[1][2].x = 5;
    q.x = 6;
    ptrs[1] = &pairs[1];
    aliases[0].a = 7;
    global_pairs[1].a = 8;
    lr[3].b = 9;
    lu[4].c = 10;
    return second_b(pairs) + third_a(ur) + one.a + un[1].c + qp->x + q.x +
           ptrs[1]->b + aliases[0].a + global_pairs[1].a + lr[3].b + lu[4].c +
           (sizeof(pair_row) == 2 * sizeof(struct P)) +
           (sizeof(untagged_row) == 3 * sizeof(int)) +
           (sizeof(union_row) == 2 * sizeof(int)) +
           (sizeof(q_grid) == 6 * sizeof(int)) +
           (sizeof(pair_ptr_row) == 2 * sizeof(struct P *)) +
           (sizeof(local_row) == 4 * sizeof(struct P)) +
           (sizeof(local_untagged) == 5) + (sizeof(global_pairs) == 16);
}
