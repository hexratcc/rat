// expect: 3
int main(int argc, char **argv)
{
    int n = argc + 2;
    long long w[n];
    w[n - 1] = 3;
    return (int) w[n - 1];
}
