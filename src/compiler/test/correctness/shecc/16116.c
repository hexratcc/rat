// expect: 15
int main()
{
    unsigned short u = 65535;
    unsigned short *p = &u;
    long v = 3;
    long *q = &v;
    u = u + 2;
    v = v + 4;
    return *p + *q * 2;
}
