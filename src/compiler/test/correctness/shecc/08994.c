// expect: 0
int plus1(int v) { return v + 1; }
int twice(int v) { return v * 2; }
int (*fps[2])(int) = {plus1, twice};
int (**fpp)(int) = fps;
struct holder { int (*fp)(int); } s = {twice};
int main(void)
{
    int (*local[2])(int) = {twice, plus1};
    if ((fps[1])(4) != 8) return 1;
    if ((*(fps[1]))(4) != 8) return 2;
    if (fps[1] != twice) return 3;
    if ((*(fpp[0]))(1) != 2) return 4;
    if ((*(s.fp))(2) != 4 || (s.fp)(3) != 6) return 5;
    if ((local[1])(1) != 2 || (*(local[0]))(1) != 2) return 6;
    if ((*(*fpp))(1) != 2) return 7;
    return 0;
}
