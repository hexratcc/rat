// expect: 11
typedef int row[2];
typedef row matrix[2];
typedef matrix cube[2];
int main(void) {
    cube value = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
    return value[1][1][1] + value[0][0][0] * 3;
}
