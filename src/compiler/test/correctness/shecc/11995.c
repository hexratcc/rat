// expect: 11
int main(void) {
    return (int[2][2]){{1, 2}, {3, 4}}[1][0] += 8;
}
