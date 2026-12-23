// expect: 0
int main(void)
{
    int n = 3;
    {
        int n[n];
        n[2] = 7;
        return (int) sizeof(n) != 12 || n[2] != 7;
    }
}
