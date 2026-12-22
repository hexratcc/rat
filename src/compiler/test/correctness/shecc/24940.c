// expect: 84
struct holder {
    int *q;
};
int main(void)
{
    int a = 3, b = 4;
    struct holder h;
    h.q = &a;
    int x = a + b;
    *h.q = 10;
    int y = a + b;
    return x * 10 + y;
}
