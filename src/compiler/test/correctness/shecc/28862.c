// expect: 0
typedef int grid[2][3];
typedef int cube[2][2][3];
typedef int *pointer_row[2];
grid *grids(void)
{
    static grid value = {{1, 2, 3}, {4, 5, 6}};
    return &value;
}
cube *cubes(void)
{
    static cube value;
    value[1][1][2] = 9;
    value[1][0][1] = 7;
    return &value;
}
static int first = 3, second = 4;
pointer_row *pointers(void)
{
    static pointer_row value = {&first, &second};
    return &value;
}
struct slots { int *a[2]; } holder;
struct slots *slots(void) { return &holder; }
int main(void)
{
    int *row = grids()[0][1];
    int (*rows)[3] = grids()[0];
    int (*plane)[3] = cubes()[0][1];
    int **pp = pointers()[0];
    if (row[2] != 6 || rows[1][0] != 4 || plane[1][2] != 9)
        return 1;
    if (*grids()[0][1] != 4 || (*grids()[0])[2] != 3 || *(grids()[0] + 1)[0] != 4)
        return 2;
    if (grids()[0] + 1 - grids()[0] != 1 || *pp[1] != 4 || cubes()[0][1][0][1] != 7)
        return 3;
    if (sizeof(grids()[0]) != 6 * sizeof(int) ||
        sizeof(grids()[0][1]) != 3 * sizeof(int) ||
        sizeof(grids()[0][1][2]) != sizeof(int) || sizeof(*grids()[0][1]) != sizeof(int))
        return 4;
    if (sizeof((*grids())[1]) != 3 * sizeof(int) ||
        sizeof((*grids())[1][2]) != sizeof(int) || (*grids())[1][2] != 6)
        return 5;
    if (sizeof(cubes()[0][1]) != 6 * sizeof(int) ||
        sizeof(pointers()[0]) != 2 * sizeof(int *) ||
        sizeof(slots()->a) != 2 * sizeof(int *))
        return 6;
    return 0;
}
