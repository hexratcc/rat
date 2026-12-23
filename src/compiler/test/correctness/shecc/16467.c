// expect: 6
typedef struct {
    int (*fn)(int);
} holder_t;

int suc(int x) { return x + 1; }

int main() {
    int (*local)(int);
    holder_t h;
    holder_t *p = &h;

    local = suc;
    h.fn = suc;
    p->fn = suc;

    return local(1) + h.fn(1) + p->fn(1);
}
