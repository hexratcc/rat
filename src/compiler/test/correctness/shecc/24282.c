// expect: 3
int g;
int main()
{
    int x = 3;
    goto out;
a:
    goto b;
b:
    if (g)
        goto a;
out:
    return x;
}
