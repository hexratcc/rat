// expect: 12
int main(void)
{
    enum local_values { local_base = 1 + 1, local_count = local_base << 1 }
        local_marker = local_count, local_next = local_marker + 1;
    return local_marker + local_next + local_base + 1;
}
