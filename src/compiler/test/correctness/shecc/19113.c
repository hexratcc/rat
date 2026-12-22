// expect: 10
static int triangular(int value)
{
    return value ? value + triangular(value - 1) : 0;
}
int main(void) { return triangular(4); }
