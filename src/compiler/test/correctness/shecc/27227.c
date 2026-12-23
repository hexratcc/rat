// expect: 0
int main(void) {
    int *p = (int[]){42, 43, 44};
    return *p == 42 ? 0 : 1;
}
