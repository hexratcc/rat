// expect: 5
int main(void)
{
    signed char value = -1;
    return (signed int)value + (signed)6 + sizeof(signed short) - 2;
}
