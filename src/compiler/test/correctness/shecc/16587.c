// expect: 10
int sum4(int first, int second, int third, int fourth)
{
    return first + second + third + fourth;
}
int main(void)
{
    int (*callback)(int, int, int, int) = sum4;
    return callback(1, 2, 3, 4);
}
