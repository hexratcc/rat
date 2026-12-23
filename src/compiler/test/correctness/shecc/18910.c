// expect: 54
struct grid { int cells[2][2][2]; };
struct grid global_grid = {.cells[1][0][1] = 2, 3, 4};
int local_grid(void) {
    struct grid value = {.cells[1][0][1] = 5, 6, 7};
    return value.cells[1][0][1] + value.cells[1][1][0] +
           value.cells[1][1][1];
}
int static_grid(void) {
    static struct grid value = {.cells[1][0][1] = 8, 9, 10};
    return value.cells[1][0][1] + value.cells[1][1][0] +
           value.cells[1][1][1];
}
int main(void) {
    return global_grid.cells[1][0][1] + global_grid.cells[1][1][0] +
           global_grid.cells[1][1][1] + local_grid() + static_grid();
}
