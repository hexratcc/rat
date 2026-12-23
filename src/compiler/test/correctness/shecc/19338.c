// expect: 12
struct static_designated_values { int first; int second; int third; };
int values(void)
{
    static struct static_designated_values value = {.third = 8, .second = 4};
    return value.first + value.second + value.third;
}
int main(void)
{
    return values();
}
