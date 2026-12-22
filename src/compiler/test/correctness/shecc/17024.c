// expect: 10
int main(void) {
    int values[2][3] = {{1}, {4, 5}};
    return values[0][0] + values[0][2] + values[1][0] + values[1][1] +
           values[1][2];
}
