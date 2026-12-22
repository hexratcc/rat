// expect: 131
typedef struct { int rank; int bounds[4]; } shape_t;
typedef struct { char c; short s; } narrow_t;
shape_t wide(void) { shape_t s = {3, {10, 20, 30, 40}}; return s; }
shape_t low(void) { shape_t s = {1, {5, 6, 7, 8}}; return s; }
int pick(int c) {
    shape_t local = {9, {1, 2, 3, 4}};
    shape_t chosen;
    chosen = c ? wide() : low();
    shape_t mixed = c ? local : low();
    narrow_t a = {1, 300}, b = {2, 400};
    narrow_t nested = c > 1 ? a : c ? b : a;
    return chosen.rank + chosen.bounds[3] + mixed.bounds[0] + mixed.rank +
           nested.s / 100;
}
int main(void) { return pick(1) + pick(0) + pick(2); }
