// expect: 10
static int values[2][3] = {{1}, {4, 5}};
int main(void) {
    return values[0][0] + values[0][2] + values[1][0] + values[1][1] +
           values[1][2];
}
