// expect: 0
int values[2][3] = {{2, 3, 5}, {7, 11, 13}};
int *(*rows)[2] = (int *[1][2]){{&values[0][1], &values[1][2]}};
int main(void) {
    int first = *rows[0][0];
    int second = *rows[0][1];
    return first != 3 || second != 13;
}
