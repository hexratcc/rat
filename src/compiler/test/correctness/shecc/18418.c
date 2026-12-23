// expect: 90
struct inner { int items[2][2]; };
struct outer { struct inner inner; int tail; };
struct outer global = {.inner.items[0][1] = 2, 3, 4, .tail = 5};
int local(void) {
    struct outer value = {.inner.items[0][1] = 6, 7, 8, .tail = 9};
    return value.inner.items[0][1] + value.inner.items[1][0] +
           value.inner.items[1][1] + value.tail;
}
int fixed(void) {
    static struct outer value =
        {.inner.items[0][1] = 10, 11, 12, .tail = 13};
    return value.inner.items[0][1] + value.inner.items[1][0] +
           value.inner.items[1][1] + value.tail;
}
int main(void) {
    return global.inner.items[0][1] + global.inner.items[1][0] +
           global.inner.items[1][1] + global.tail + local() + fixed();
}
