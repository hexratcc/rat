// expect: 0
int main()
{
    /* Test pointer compound literal with zero */
    int *p = (int*){0};
    return p ? 1 : 0;
}
