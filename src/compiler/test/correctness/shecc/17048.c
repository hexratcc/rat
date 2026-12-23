// expect: 1
static int values[2][2][2] = {{{1}}};
int main(void) {
    return values[0][0][0] + values[0][0][1] + values[0][1][0] +
           values[1][0][0];
}
