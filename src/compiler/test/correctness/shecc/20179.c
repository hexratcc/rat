// expect: 0
typedef int (*unary_t)(int);
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
int (**gp)(int) = &(int (*)(int)){inc};
unary_t *gt = &(unary_t){dec};
int (**gn)(int) = &(int (*)(int)){0};
int main(void)
{
    int r = (*gp)(3) != 4 || (*gt)(3) != 2 || *gn != 0;
    *gp = dec;
    return r || (*gp)(3) != 2;
}
