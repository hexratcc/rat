// expect: 3
#define CAT(a, b) a##b
int main()
{
    return CAT(1, ) + CAT(, 2);
}
