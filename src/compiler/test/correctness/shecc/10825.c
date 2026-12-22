// expect: 2
int main(void) {
    _Bool rows[1][1] = { { 1 } };
    _Bool (*p)[1] = rows;
    _Bool value = ++(*p)[0];
    return value + rows[0][0];
}
