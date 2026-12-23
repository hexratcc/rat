// expect: 9
int target(int x) { return x + 3; }
int replacement(int x) { return x + 8; }

int main() {
    int (*target)(int);
    int (*copy)(int);

    target = replacement;
    copy = target;
    return copy(1);
}
