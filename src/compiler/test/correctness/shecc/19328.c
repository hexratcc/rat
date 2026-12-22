// expect: 9
int inferred_entries[] = {[3] = 7, [1] = 2};
int main(void)
{
    return inferred_entries[0] + inferred_entries[1] +
           inferred_entries[2] + inferred_entries[3];
}
