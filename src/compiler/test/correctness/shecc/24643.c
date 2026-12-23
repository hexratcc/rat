// expect: 5
#define ID(x) x
int add(int p, int q)
{
    return p + q;
}
int main()
{
    return ID(add(2, 3));
}
