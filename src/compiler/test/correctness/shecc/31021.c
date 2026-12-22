// expect: 0
int main(void)
{
    int n = 3;
    int a[n];
    char b[sizeof a], c[sizeof((a))];
    static char fixed[sizeof a[0]];
    int i = 0;
again:
    {
        int x[n];
        x[0] = ++i;
        if (x[0] < 5)
            goto again;
        goto outside;
    }
outside:
    return sizeof b != 12 || sizeof c != 12 || sizeof fixed != 4;
}
