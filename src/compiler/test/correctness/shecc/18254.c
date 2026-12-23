// expect: 32
struct array_inner { int items[4]; };
struct array_outer { int prefix; struct array_inner inner; int suffix; };
struct array_outer global_array = {.inner.items[2] = 7, .suffix = 5};
int main(void) {
    struct array_outer local_array = {.inner.items[1] = 9,
                                      .inner.items[3] = 11};
    return global_array.inner.items[0] + global_array.inner.items[2] +
           global_array.suffix + local_array.inner.items[1] +
           local_array.inner.items[3];
}
