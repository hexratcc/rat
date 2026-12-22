// expect: 17
int main() {
    int grid[2][3];

    grid[0][0] = 5;
    grid[0][1] = 10;
    grid[0][2] = 15;
    grid[1][0] = 20;
    grid[1][1] = 25;
    grid[1][2] = 30;

    /* Test complex expression with 2D array elements */
    return (grid[0][1] + grid[0][2]) / 2 + grid[1][0] / 4; /* (10+15)/2 + 20/4 = 12 + 5 = 17 */
}
