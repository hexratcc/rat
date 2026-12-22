// expect: 3
int main(void) {
    enum typed_local_values { first = 2, second = first + 1U };
    return second;
}
