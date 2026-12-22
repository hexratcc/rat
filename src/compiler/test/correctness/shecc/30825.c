// expect: 0
static int check(int choose)
{
    int n = 3, calls = 0;
    int a[n];
    int other[n];
    char b[sizeof *(&a)];
    char c[sizeof *(&(a))];
    char d[sizeof *(choose ? &a : &other)];
    char e[sizeof a[calls++]];
    a[2] = 7;
    return sizeof b != 12 || sizeof c != 12 || sizeof d != 12 ||
           sizeof e != 4 || calls != 0 ||
           sizeof *(choose ? &a : &other) != 12 ||
           (char *)((choose ? &a : &other) + 1) -
               (char *)(choose ? &a : &other) != 12 ||
           sizeof *(choose ? &a : (choose ? 0 : &a)) != 12 ||
           sizeof *(choose ? 0 : &a) != 12 ||
           sizeof *(choose ? (void *)0 : &a) != 12 ||
           sizeof *(choose ? &a : (void *)0) != 12;
}
int main(void) { return check(0) || check(1); }
