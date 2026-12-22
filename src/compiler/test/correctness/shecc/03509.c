// expect: 4
int main(void)
{
    unsigned int bits = 2147483647;
    bits = bits + bits + 1;
    return (bits >> 31) + (bits / 2 == 2147483647) +
           (bits / 3 == 1431655765) + (bits > 0);
}
