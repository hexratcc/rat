// expect: 0
int main(void) {
    int row[3] = {1, 2, 3};
    typedef int (*row_pointer)[3];
    row_pointer p = &row;
    int i = 0;
    int value = ((*p)[i++] += 4);
    return value != 5 || i != 1 || (*p)[0] != 5;
}
