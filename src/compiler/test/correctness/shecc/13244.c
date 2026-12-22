// expect: 120
typedef int global_typedef_row_t[2];
typedef global_typedef_row_t global_typedef_plane_t[3];
typedef global_typedef_plane_t global_typedef_cube_t[2];
typedef global_typedef_cube_t global_typedef_hyper_t[2];
typedef global_typedef_hyper_t global_typedef_hyper_alias_t;
int main(void) {
    global_typedef_hyper_alias_t values = {0};
    values[1][1][2][1] = 24;
    return sizeof(global_typedef_hyper_alias_t) + values[1][1][2][1];
}
