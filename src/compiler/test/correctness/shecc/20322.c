// expect: 0
int inc(int x) { return x + 1; }
int (*f)(int) = inc;
int (**s)(int) = &f;
int (***t)(int) = &s;
void *erased = &t;
int size3 = sizeof(int (***)(int));
int main(void)
{
    int (****u)(int) = (int (****)(int)) erased;
    int (***v)(int) = (int (***)(int)){&s};
    int (****w)(int) = &(int (***)(int)){t};
    char *(***x)(void) = (char *(***)(void)) 0;
    return (***u)(1) != 2 || (**v)(2) != 3 || (***w)(3) != 4 || x != 0 ||
           size3 != sizeof(void *) ||
           sizeof((int (****)(int)) erased) != sizeof(void *);
}
