// expect: 24
int main(void) {
    return sizeof((int[2][3]){{1, 2, 3}, {4, 5, 6}});
}
