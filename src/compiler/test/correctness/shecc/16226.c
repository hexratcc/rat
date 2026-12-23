// expect: 0
int plus1(int value) { return value + 1; }
int (*first)(int) = &*(plus1);
int (*second)(int) = (*&plus1);
int (*third)(int) = (&*plus1);
int (*fourth)(int) = &(*plus1);
int (*fifth)(int) = *(&plus1);
int main(void) {
    return first(1) != 2 || second(2) != 3 || third(3) != 4 ||
           fourth(4) != 5 || fifth(5) != 6;
}
