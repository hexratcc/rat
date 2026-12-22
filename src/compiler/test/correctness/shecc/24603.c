// expect: 123
#define JOIN3(a, b, c) a##b##c
int main()
{
    return JOIN3(1, 2, 3);
}
