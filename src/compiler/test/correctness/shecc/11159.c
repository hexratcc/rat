// expect: 3
int main(void) {
    int first = 0, second = 0;
    (first = 1, second = 2);
    return first + second;
}
