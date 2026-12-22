// expect: 4
int main(void)
{
    enum local_values { local_base = 1 + 1, local_count = local_base << 1, };
    return local_count;
}
