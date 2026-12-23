// expect: 0
int main(void)
{
    int values[4];
    int *cursor = values;
    char byte = 0;

    if (sizeof cursor + 1 != sizeof(int *) + 1) return 1;
    if (sizeof values + 1 != 4 * sizeof(int) + 1) return 2;
    if (sizeof byte + 1 != 2) return 3;
    if (sizeof (cursor) + 1 != sizeof(int *) + 1) return 4;
    return 0;
}
