// expect: 2
int main(void) {
    int first = 1, second = 2;
    int * const fixed = &first;
    int * const *indirect = &fixed;
    indirect = &fixed;
    return **indirect + (*fixed == first);
}
