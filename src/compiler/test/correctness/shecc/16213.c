// expect: 0
int plus1(int value) { return value + 1; }
int (*first)(int) = &*plus1;
int (*second)(int) = *&plus1;
struct callbacks { int (*third)(int); int (*fourth)(int); };
struct callbacks grouped = {&*plus1, *&plus1};
int (*array[2])(int) = {&*plus1, *&plus1};
int main(void) {
    return first(1) != 2 || second(2) != 3 || grouped.third(3) != 4 ||
           grouped.fourth(4) != 5 || array[0](5) != 6 || array[1](6) != 7;
}
