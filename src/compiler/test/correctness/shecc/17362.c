// expect: 42
typedef struct {
    int x;
    int y;
} Point;

int main() {
    Point grid[2][2];

    grid[0][0].x = 1;
    grid[0][0].y = 2;
    grid[0][1].x = 3;
    grid[0][1].y = 4;
    grid[1][0].x = 5;
    grid[1][0].y = 6;
    grid[1][1].x = 7;
    grid[1][1].y = 8;

    /* Sum all x values: 1 + 3 + 5 + 7 = 16 */
    /* Sum all y values: 2 + 4 + 6 + 8 = 20 */
    /* Return total of x[1][1] * y[1][0] = 7 * 6 = 42 */
    return grid[1][1].x * grid[1][0].y;
}
