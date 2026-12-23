// expect: 17
int main(void) {
    int rows[2][2] = { { 4, 9 }, { 6, 8 } };
    int (*p)[2] = &rows[1];
    int (*old)[2] = p--;
    return old[0][1] + p[0][1];
}
