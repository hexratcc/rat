// expect: 31
int accumulate(int *restrict destination, const int *restrict source) {
    *destination += *source;
    return *destination;
}
int main(void) {
    int left = 4;
    int right = 5;
    int *restrict local = &left;
    const int *restrict input = &right;
    int *cast_local = (int *restrict) local;
    return (accumulate(local, input) == 9) +
           2 * (left == 9) +
           4 * (accumulate(cast_local, input) == 14) +
           8 * (*input == 5) +
           16 * (cast_local == &left);
}
