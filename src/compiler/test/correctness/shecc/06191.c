// expect: 0
typedef int *ip;
typedef ip (*rows_t)[2];
typedef ip (*grid_t)[2][3];
typedef int *(*direct_t)[2];
int a = 1, b = 2;
int *arr[2] = {&a, &b};
int *grid[2][3] = {{&a, &b, &a}, {&b, &a, &b}};
rows_t global_rows = &arr;
int main(void)
{
    rows_t r = &arr;
    grid_t g = &grid;
    direct_t d = &arr;
    (*r)[0] = &b;
    return *(*r)[1] != 2 || *r[0][0] != 2 || *(*global_rows)[0] != 2 ||
           *(*g)[1][2] != 2 || *(*d)[1] != 2 || sizeof(*r) != 2 * sizeof(ip) ||
           sizeof(*g) != 6 * sizeof(ip) || sizeof(rows_t) != sizeof(void *);
}
