// expect: 0
int main(void)
{
    int n = 3, i = 0;
    int a[n];
    int size = sizeof *((i++ ? &a : &a));
    if (i != 1 || size != 12)
        return 1;
    char b[sizeof *((i++ ? &a : &a))];
    if (i != 2 || sizeof b != 12)
        return 2;
    size = sizeof ((&a)[i++ - 2]);
    if (i != 3 || size != 12)
        return 3;
    size = sizeof a[i++];
    return i != 3 || size != 4;
}
