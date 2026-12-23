// expect: 42
struct holder {
    int *ptr;
};

int *pick(int *p, int take)
{
    if (take)
        return p;
    return 0;
}

int main() {
    int v = 42;
    int *p = &v;
    int *n = 0;
    struct holder h;
    int seen = 0;

    if (!p)
        return 1;
    if (n)
        return 2;
    if (p == 0)
        return 3;
    if (n != 0)
        return 4;

    while (n)
        return 5;

    seen = p ? 1 : 0;
    if (!seen)
        return 6;
    seen = n ? 1 : 0;
    if (seen)
        return 7;

    if (p && !n)
        seen = 2;
    if (seen != 2)
        return 8;
    if (n || !p)
        return 9;

    /* A pointer that reaches the test through a return value or a struct
     * field has been through a store and a reload on the way.
     */
    if (!pick(p, 1))
        return 10;
    if (pick(p, 0))
        return 11;

    h.ptr = n;
    if (h.ptr)
        return 12;
    h.ptr = p;
    if (!h.ptr)
        return 13;

    int *q = h.ptr;
    return *q;
}
