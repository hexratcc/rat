// expect: 2
int main(void) {
    int rows[1][2] = { { 4, 9 } };
    int (*p)[2] = rows;
    (*p)[0] -= 2;
    return rows[0][0];
}
