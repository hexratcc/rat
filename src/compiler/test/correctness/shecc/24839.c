// expect: 4
int A(int x)
{
    return 2;
}
#define A(x) x + B(x)
#define B(x) x + A(x)
int main()
{
    return A(1);
}
