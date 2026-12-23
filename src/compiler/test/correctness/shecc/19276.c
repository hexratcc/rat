// expect: 10
int values(void)
{
    static int left[2] = {1, 2}, right[2] = {3, 4};
    return left[0] + left[1] + right[0] + right[1];
}
int main(void)
{
    return values();
}
