// expect: 11
struct static_compound_inner { int left; int right; };
struct static_compound_outer { struct static_compound_inner inner; int tail; };
int static_nested_compound_literal(void)
{
    static struct static_compound_outer value =
        (struct static_compound_outer){.inner.right = 7, .tail = 4};
    return value.inner.left + value.inner.right + value.tail;
}
int main(void) { return static_nested_compound_literal(); }
