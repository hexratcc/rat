// expect: 0
int plus1(int v) { return v + 1; }
int twice(int v) { return v * 2; }
int (*fps[2])(int) = {plus1, twice};
int apply(int (**cb)(int), int v) { return (**cb)(v) + (*cb)(v); }
int main(void)
{
    int (*local[2])(int) = {twice, plus1};
    int (**pp)(int) = fps;
    int (**qq)(int) = &fps[1];
    int (**rr)(int);
    rr = local;
    if ((**pp)(1) != 2 || pp[1](3) != 6) return 1;
    if ((**qq)(3) != 6 || qq != &fps[1]) return 2;
    if (apply(fps, 2) != 6 || apply(local, 2) != 8) return 3;
    if (apply(&fps[1], 1) != 4) return 4;
    if ((*rr)(1) != 2 || rr[1](1) != 2) return 5;
    return 0;
}
