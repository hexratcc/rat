// expect: 42
#define EMPTY
#define NOTHING(x)
EMPTY int main(void)
{
    NOTHING(1)
    EMPTY return 42;
}
