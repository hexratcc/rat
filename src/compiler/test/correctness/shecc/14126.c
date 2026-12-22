// expect: 5
signed sum(signed int left, signed right)
{
    signed char delta = -1;
    signed short extra = 1;
    return left + right + delta + extra;
}
int main(void)
{
    return sum(2, 3);
}
