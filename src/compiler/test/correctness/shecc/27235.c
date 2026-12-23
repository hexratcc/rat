// expect: 0
int main()
{
    /* Test NULL pointer compound literal */
    int *p = (int*){};
    return p ? 1 : 0;
}
