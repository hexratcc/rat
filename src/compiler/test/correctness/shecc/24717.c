// expect: 15
#define TAIL(a, ...) (a + 0 __VA_ARGS__)
#define SPELL(a, ...) #__VA_ARGS__
#define JOIN(a, ...) a ## __VA_ARGS__
int main()
{
    int v = 4;
    return TAIL(3) + TAIL(1, +2) + sizeof(SPELL(9)) + JOIN(v) + JOIN(v, );
}
