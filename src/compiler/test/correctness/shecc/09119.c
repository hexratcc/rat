// expect: 0
int plus1(int value) { return value + 1; }
int twice(int value) { return value * 2; }
int (*fps[2])(int) = {plus1, twice};
int (**fpp)(int) = fps;
struct holder { int (*fp)(int); } s = {twice};
int main(void) {
    struct holder *sp = &s;
    int (*local[2])(int) = {twice, plus1};
    int (*copy)(int) = *s.fp;
    if ((*fps[1])(4) != 8 || (**fpp)(4) != 5 || (*s.fp)(4) != 8) return 1;
    if ((*fps)(4) != 5 || (**fps)(4) != 5 || (*sp->fp)(1) != 2) return 2;
    if ((*local[1])(1) != 2 || (**local)(3) != 6 || copy(5) != 10) return 3;
    if ((***fpp)(2) != 3) return 4;
    return 0;
}
