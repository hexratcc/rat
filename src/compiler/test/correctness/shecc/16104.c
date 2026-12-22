// expect: 3
int main()
{
    char c = 'a';
    char *p = &c;
    c = 'b';
    int r = *p;
    *p = 'c';
    return r + c - 'a' - 'a';
}
