// expect: 18
int sum(void) {
    enum { K = 1 };
    static int values[3] = {5, 6, 7};
    static int *slots[2] = {&values[K], &values[0] + K};
    static int *single = &values[K];
    return *slots[0] + *slots[1] + *single;
}
int main(void) { return sum(); }
