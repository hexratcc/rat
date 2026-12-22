// expect: 30
int main(void) {
    typedef int table_t[2][3];
    table_t table = { { 1, 2, 3 }, { 4, 5, 6 } };
    return table[1][2] + sizeof(table_t);
}
