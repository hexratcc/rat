// expect: 3
int main()
{
    int x = 3;
    goto out;
a:
    x++;
    goto b;
b:
    goto a;
out:
    return x;
}
