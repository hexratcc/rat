// expect: 24
struct nested_leaf { int first; int second; };
struct nested_outer { int prefix; struct nested_leaf inner; int suffix; };
struct nested_outer global_nested = {.inner.second = 7, .suffix = 5};
int main(void) {
    struct nested_outer local_nested = {.inner.first = 3, .inner.second = 4,
                                        .suffix = 5};
    return global_nested.inner.first + global_nested.inner.second +
           global_nested.suffix + local_nested.inner.first +
           local_nested.inner.second + local_nested.suffix;
}
