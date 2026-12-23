// expect: 11
#define CAT(a, b) a##b
int foobar()
{
    return 11;
}
int main()
{
    return CAT(foo, bar)();
}
