// expect: 0
struct point { int x, y; };
struct grid { int tag; int cells[2][3]; struct point points[2][2]; };
struct grid global_grid = { 7, { { 1, 2, 3 }, { 4, 5, 6 } },
                            { { { 1, 2 }, { 3, 4 } }, { { 5, 6 }, { 7, 8 } } } };
int third(const int *row) { return row[2]; }
int main(void) {
    struct grid local = global_grid;
    struct grid *pointer = &local;
    int *cells = local.cells[1];
    struct point *points = pointer->points[1];
    struct point matrix[2][2] = { { { 1, 2 }, { 3, 4 } }, { { 5, 6 }, { 7, 8 } } };
    struct point *row = matrix[1];
    struct point *second = matrix[0] + 1;
    return cells[0] != 4 || third(pointer->cells[0]) != 3 ||
           *(global_grid.cells[1] + 2) != 6 || points[1].x != 7 ||
           pointer->points[1]->y != 6 || row[1].y != 8 || matrix[1]->x != 5 ||
           second->x != 3;
}
