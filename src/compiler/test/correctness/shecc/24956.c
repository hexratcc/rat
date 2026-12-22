// expect: 3
int main(void)
{
    int a = 3, b = 4, s = 0;
    int *p = &a;
    for (int k = 0; k < 3; k++) {
        int x = a + b;
        *p = *p + 1;
        int y = a + b;
        s += y - x;
    }
    return s;
}
