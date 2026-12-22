// expect: 44
struct grid { int cells[2][2][2][2]; int tail; };
static struct grid file_grid = {.cells[1][0][1][1] = 7, 8, 9, .tail = 5};
int main(void) {
    struct grid local_grid = {.cells[0][1][0][1] = 4, 5, .tail = 6};
    return file_grid.cells[1][0][1][1] + file_grid.cells[1][1][0][0] +
           file_grid.cells[1][1][0][1] + file_grid.tail +
           local_grid.cells[0][1][0][1] + local_grid.cells[0][1][1][0] +
           local_grid.tail;
}
