// expect: 14
int main(void)
{
    enum local_values { local_base = 2, local_count = local_base << 1 };
    enum local_values local_marker = local_count;
    enum local_values local_next = local_marker + local_base + 4;
    return local_marker + local_next;
}
