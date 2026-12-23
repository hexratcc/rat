// expect: 1
int main(void) {
    _Bool rows[1][1] = { { 1 } };
    _Bool (*p)[1] = rows;
    (*p)[0] += 1;
    return rows[0][0];
}
