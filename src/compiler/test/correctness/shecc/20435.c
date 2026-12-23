// expect: 0
typedef int (*UP)(int);
int inc(int x) { return x + 1; }
UP slot = inc;
UP *get(void) { return &slot; }
UP *(*pg)(void) = get;
int main(void)
{
    UP *s = get();
    return (*s)(1) != 2 || (*get())(2) != 3 || (*pg())(3) != 4;
}
