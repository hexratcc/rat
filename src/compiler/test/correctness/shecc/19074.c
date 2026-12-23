// expect: 1
static char inferred_file_scope_string[] = "map";

int inferred_static_string(void)
{
    static char buffer[] = "cat";
    buffer[0] = 'C';
    return buffer[0] == 'C' && buffer[1] == 'a' && buffer[2] == 't' &&
           sizeof(buffer) == 4;
}
int inferred_for_string(void)
{
    int n = 0;
    for (char word[] = "go"; word[n]; n++)
        ;
    return n == 2;
}
int inferred_for_array(void)
{
    int total = 0;
    for (int values[] = {2, 3}; values[0] && sizeof(values) == 8;
         values[0] = 0)
        total = values[0] + values[1];
    return total == 5;
}
int inferred_file_scope_string_test(void)
{
    inferred_file_scope_string[0] = 'M';
    return inferred_file_scope_string[0] == 'M' &&
           inferred_file_scope_string[1] == 'a' &&
           sizeof(inferred_file_scope_string) == 4;
}
int main(void)
{
    return inferred_static_string() && inferred_for_string() &&
           inferred_for_array() && inferred_file_scope_string_test();
}
