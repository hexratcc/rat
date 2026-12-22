// expect: 13
int main(void) {
    int values[2][2][2] = {1, 2, 3, 4, 5, 6, 7, 8};
    return values[1][0][1] + values[1][1][0];
}
