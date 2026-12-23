// expect: 1
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    typedef int (*row_pointer)[2];
    typedef row_pointer row_pointer_alias;
    row_pointer p = &rows[0];
    row_pointer_alias q = p;
    return p == q;
}
