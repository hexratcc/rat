// expect: 5
int suc(int x) { return x + 1; }

int main() {
    int (*first)(int);
    int (*second)(int);

    first = suc;
    second = first;
    return second(4);
}
