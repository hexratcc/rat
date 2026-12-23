// expect: 0
int main(void)
{
    int n = 3, i = 0;
    for (int a[n]; i < 3; i++) {
        a[0] = i;
        if (i == 1) continue;
        if (i == 2) break;
    }
    goto done;
done:
    return i != 2;
}
