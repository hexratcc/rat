// expect: 0
int plus1(int v) { return v + 1; }
int twice(int v) { return v * 2; }
int (*fps[3])(int) = {plus1, twice, plus1};
int (**gend)(int) = fps + 3;
int (**gmid)(int) = fps + 1;
struct box { int (**slots)(int); } gbox = {fps};
int main(void)
{
    int (*local[2])(int) = {twice, plus1};
    int (**p)(int) = fps + 1;
    int (**q)(int) = 1 + fps;
    int (**r)(int) = local + 1;
    int (**e)(int) = fps;
    int n = 0;
    if ((**p)(3) != 6 || (*q)(1) != 2 || gmid != p) return 1;
    if (gend - fps != 3 || p - fps != 1 || fps + 2 - p != 1) return 2;
    p = p + 1;
    p -= 2;
    ++p;
    p++;
    gbox.slots += 2;
    if (p != fps + 2 || gbox.slots != gend - 1) return 3;
    if ((*(fps + 2))(4) != 5 || (*(r - 1))(1) != 2) return 4;
    if (*(fps + 1) != twice || p[-1] != twice || !(p > fps)) return 5;
    while (e != gend)
        n += (*e++)(1);
    return n != 6;
}
