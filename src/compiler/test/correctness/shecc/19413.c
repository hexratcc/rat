// expect: 15
struct static_grid { int values[2][2]; int tail; };
int values(void)
{
    static struct static_grid grid = {{{1, 2}, {3, 4}}, 5};
    return grid.values[0][0] + grid.values[0][1] + grid.values[1][0] +
           grid.values[1][1] + grid.tail;
}
int main(void)
{
    return values();
}
