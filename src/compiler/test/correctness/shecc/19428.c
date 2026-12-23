// expect: 62
int first(void)
{
    static int value = 10;
    return value++;
}
int second(void)
{
    static int value = 20;
    return value++;
}
int main(void)
{
    return first() + second() + first() + second();
}
