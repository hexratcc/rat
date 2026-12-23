// expect: 5
typedef struct {
    int (*fn)(int);
} holder_t;

int suc(int x) { return x + 1; }

int call(holder_t *direct) {
    holder_t **indirect = &direct;
    return direct == *indirect ? direct->fn(4) : 1;
}

int main() {
    holder_t h;
    h.fn = suc;
    return call(&h);
}
