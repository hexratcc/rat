// expect: 155
typedef struct {
    int (*add)(int, int);
} pair_holder_t;

int add(int a, int b) { return a + b; }
int one(int x) { return x + 100; }
int get_right() { return 20; }

int main() {
    pair_holder_t h;
    int left = 10;
    int right = get_right();
    h.add = add;
    return h.add(left, right) + one(5) + right;
}
