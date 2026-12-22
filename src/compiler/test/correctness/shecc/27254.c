// expect: 0
int main()
{
    char *p = (char*){};
    return p ? 1 : 0;
}
