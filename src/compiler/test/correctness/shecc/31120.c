// expect: 0
int main(int argc, char **argv)
{
    int n = argc + 2;
    int a[n];
    return sizeof (a)[0] != sizeof(int) || sizeof(a) != n * sizeof(int);
}
