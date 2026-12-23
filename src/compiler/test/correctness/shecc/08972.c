// expect: 0
int plus1(int v) { return v + 1; }
int twice(int v) { return v * 2; }
int (*fps[2])(int) = {plus1, twice};
int (**fpp)(int) = fps;
struct holder { int (**slots)(int); } h = {fps};
int call_at(int (**cb)(int), int i, int v) { return cb[i](v) + (*cb[i])(v); }
int main(void)
{
    int (*one)(int) = fpp[1];
    if (fpp[1] == 0) return 1;
    if (fpp[1] != twice) return 2;
    if (fpp[0] != plus1) return 3;
    if (fpp[0](1) != 2 || (*fpp[1])(6) != 12 || one(4) != 8) return 4;
    if (h.slots[1](2) != 4 || (*h.slots[0])(2) != 3) return 5;
    return call_at(fpp, 1, 3) != 12;
}
