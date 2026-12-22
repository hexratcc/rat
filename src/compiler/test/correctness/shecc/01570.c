// expect: 0
int main(void) {
    return sizeof(int[2]) != 2 * sizeof(int) ||
           sizeof(int[2][3]) != 6 * sizeof(int);
}
