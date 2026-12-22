// expect: 7
typedef int row[2];
typedef row matrix[2];
int main(void) {
    matrix value = {{1, 2}, {3, 4}};
    return value[1][1] + value[0][0] * 3;
}
