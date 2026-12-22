// expect: 6
typedef int grid[2][3];
grid *grids(void) {
    static grid value = {{1, 2, 3}, {4, 5, 6}};
    return &value;
}
int main(void) { return grids()[0][1][2]; }
