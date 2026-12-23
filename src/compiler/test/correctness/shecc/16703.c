// expect: 42
struct pair { int left; int right; };
struct holder { int (*fn)(struct pair); };
int total(struct pair p) { p.right = 12; return p.left + p.right; }
int main() {
    struct pair p = {30, 3};
    struct holder h;
    h.fn = total;
    return h.fn(p) == 42 && p.right == 3 ? 42 : 1;
}
