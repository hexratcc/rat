// expect: 3
typedef int T;
int main(void) {
    int T = 2;
    int s = 0;
    for (T = 0; T < 3; T++)
        s += T;
    return s;
}
