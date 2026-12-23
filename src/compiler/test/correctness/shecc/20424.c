// expect: 0
int inc(int x) { return x + 1; }
int (*slot)(int) = inc;
int (**get(void))(int) { return &slot; }
int (**(*pg)(void))(int) = get;
int main(void)
{
    int (**s)(int) = get();
    return (*s)(1) != 2 || (*get())(2) != 3 || (*pg())(3) != 4;
}
