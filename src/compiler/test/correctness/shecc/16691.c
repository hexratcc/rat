// expect: 42
struct pair { int left; int right; };
int total(struct pair p) { p.left = 30; return p.left + p.right; }
int main() {
    struct pair p = {3, 12};
    int (*fn)(struct pair) = total;
    return fn(p) == 42 && p.left == 3 ? 42 : 1;
}
