// expect: 0
int plus1(int v) { return v + 1; }
int twice(int v) { return v * 2; }
int (*fps[2])(int) = {plus1, twice};
int inner(int (**cb)(int), int v) { return cb[1](v); }
int unsized(int (*cb[])(int), int v);
int unsized(int (**cb)(int), int v) { return (*cb[1])(v) + (**cb)(v); }
int sized(int (*cb[2])(int), int v)
{
    int (*first)(int) = cb[0];
    if (sizeof cb != sizeof(void *) || cb[0] != plus1) return 100;
    cb = fps;
    return first(v) + cb[1](v) + inner(cb, v);
}
int main(void)
{
    if (unsized(fps, 5) != 16) return 1;
    return sized(fps, 3) != 16;
}
