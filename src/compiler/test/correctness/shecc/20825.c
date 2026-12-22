// expect: 0
int x;
int f(void) { return 1; }
int *t[2] = { &x, (int *) 4 };
void *u[2] = { 0, &x };
int *p = (int *) 8;
int (*fs[2])(void) = { f, (int (*)(void)) 0 };
int main(void)
{
    return t[0] != &x || t[1] != (int *) 4 || u[1] != &x || p != (int *) 8 ||
           fs[0]() != 1 || fs[1] != 0;
}
