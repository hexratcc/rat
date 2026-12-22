// expect: 0
int main(void)
{
    int n = 3, calls = 0;
    int a[n];
    int fixed[3];
    int (*rows[1])[3] = { &fixed };
    char b[sizeof((calls++, a))];
    if (sizeof b != sizeof(int *) || calls != 0)
        return 1;
    if (sizeof((calls++, a)) != sizeof(int *) ||
        sizeof((calls++, fixed)) != sizeof(int *) ||
        sizeof((calls++, *(&a))) != sizeof(int *) || calls != 0)
        return 2;
    int size = sizeof *((calls++, &a));
    return size != 12 || calls != 1 ||
           sizeof *((0, rows)[0]) != sizeof fixed;
}
