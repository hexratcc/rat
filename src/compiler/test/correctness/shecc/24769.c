// expect: 15
#define ADD_PARAMS(a, b) ((a) + (b))
int main()
{
    int x = 5, y = 10;
    return ADD_PARAMS(x, y);
}
