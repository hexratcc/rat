// expect: 9
int main(void) {
    for (typedef int row_t[2]; sizeof(row_t) == 8; ) {
        row_t row = { 4, 5 };
        return row[0] + row[1];
    }
}
