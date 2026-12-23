// expect: 8
int main(void) {
    typedef int row_t[2];
    typedef row_t row_alias_t;
    return sizeof(row_alias_t);
}
