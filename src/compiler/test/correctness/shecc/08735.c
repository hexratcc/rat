// expect: 7
int main(void) {
    typedef int T;
    typedef int *P;
    int values[2] = { 3, 4 };
    int s = 0;
    for (T i = 0; i < 2; i++)
        s += i;
    for (P p = values; p != values + 2; p++)
        s += *p;
    return s - 1;
}
