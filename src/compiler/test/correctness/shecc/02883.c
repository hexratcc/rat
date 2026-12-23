// expect: 2
struct S { int a; int b : 3; };
volatile struct S s;
int main(void)
{
    int x = (s.b = 5);
    s.a = 7;
    return (x == -3) + (s.b == -3) - (s.a != 7);
}
