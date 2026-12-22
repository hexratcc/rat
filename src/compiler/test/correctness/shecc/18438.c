// expect: 14
struct inner { int cells[2][2][2]; };
struct outer { struct inner inner; int tail; };
struct outer value = {.inner.cells[1][0][1] = 2, 3, 4, .tail = 5};
int main(void) {
    return value.inner.cells[1][0][1] + value.inner.cells[1][1][0] +
           value.inner.cells[1][1][1] + value.tail;
}
