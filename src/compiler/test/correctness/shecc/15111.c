// expect: 120
int main(void)
{
    int a[64];
    int i;
    int sum = 0;
    int *pi = &i;
    for (int k = 0; k < 64; k++)
        a[k] = k;
    i = 0;
loop:
    sum = sum + a[i * 4];
    *pi = *pi + 1;
    i = i + 1;
    if (i >= 12)
        goto done;
    goto loop;
done:
    return sum;
}
