// expect: 0
int fold_add(int a, int b, int c)
{
    int k = 0;
    int r = k + b;
    return r + (k >> a);
}

int fold_neg(int a, int b, int c)
{
    int k = 0;
    int r = k - b;
    return r + (k >> a);
}

int fold_zero(int a, int b, int c)
{
    int k = 0;
    int r = k * b;
    return r + (k >> a);
}

int fold_one(int a, int b, int c)
{
    int k = 1;
    int r = k * b;
    return r + (k >> a);
}

int main()
{
    int bad = 0;
    if (fold_add(1, 5, 64) != 5)
        bad |= 1;
    if (fold_neg(1, 5, 64) != -5)
        bad |= 2;
    if (fold_zero(1, 5, 64) != 0)
        bad |= 4;
    if (fold_one(1, 5, 64) != 5)
        bad |= 8;
    return bad;
}
