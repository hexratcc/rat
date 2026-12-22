// expect: 6
typedef int matrix[2][3];
int main(void) {
    return (matrix){{1, 2, 3}, {4, 5, 6}}[1][2];
}
