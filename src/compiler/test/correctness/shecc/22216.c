// expect: 13
struct sizeof_walker_boundary_inner { int values[2][3]; };
struct sizeof_walker_boundary_holder { struct sizeof_walker_boundary_inner rows[2]; };
int main(void) {
    struct sizeof_walker_boundary_holder value;
    return sizeof value.rows[1].values[1] + 1;
}
