// expect: 0
typedef int *pointer_row[2];
static int first = 3, second = 4;
pointer_row values = {&first, &second};
pointer_row *rows(void) { return &values; }
int main(void)
{
    int **loaded = *rows();
    if (*(*rows())[1] != 4 || (*rows())[0] != &first)
        return 1;
    if (*loaded[1] != 4 || sizeof((*rows())[1]) != sizeof(int *))
        return 2;
    if (sizeof(*rows()) != 2 * sizeof(int *) || *rows()[0][1] != 4)
        return 3;
    (*rows())[1] = &first;
    if (*values[1] != 3)
        return 4;
    return 0;
}
