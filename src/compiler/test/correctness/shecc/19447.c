// expect: 24
int nested_static_values(void)
{
    static int value = 1;
    int outer = value++;
    {
        static int value = 10;
        return outer + value++;
    }
}
int main(void)
{
    return nested_static_values() + nested_static_values();
}
