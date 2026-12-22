// expect: 0
typedef int (*unary_t)(int);
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
char *name(void) { return "ab"; }
int main(void)
{
    int (*f)(int) = (int (*)(int)){inc};
    int (**p)(int) = &(int (*)(int)){inc};
    int (*z)(int) = (int (*)(int)){0};
    char *(*n)(void) = (char *(*)(void)){name};
    unary_t t = (unary_t){dec};
    int (**q)(int) = (int (**)(int)){p};
    *p = dec;
    return f(1) != 2 || (*p)(2) != 1 || z != 0 || n()[1] != 'b' || t(5) != 4 ||
           (*q)(9) != 8 || (int (*)(int)){inc}(4) != 5;
}
