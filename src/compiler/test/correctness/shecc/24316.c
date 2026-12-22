// expect: 10
int main()
{
    int vars0;

    vars0 = 0;
BB1:
    if (!(vars0 < 10)) goto BB6;
    vars0++;
    goto BB1;
BB6:
    return vars0;
}
