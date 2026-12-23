// expect: 0
struct triple { int a; int b; int c; };
struct tag { char x; };
struct triple make(void) { struct triple s = {1, 2, 3}; return s; }
struct triple scaled(int k);
struct tag make_tag(void) { struct tag t = {'q'}; return t; }
unsigned char small(void) { return 200; }
struct triple (*g_make)(void) = make;
struct triple (*g_scaled)(int);
struct tag (*tag_fn)(void) = make_tag;
struct triple (*g_table[2])(int) = {scaled, scaled};
unsigned char (*small_fn)(void) = small;
int after[2] = {11, 22};
struct holder {
    int id;
    struct triple (*fn)(int);
    struct tag (*tags[2])(void);
};
struct holder g_holder = {9, scaled, {make_tag, make_tag}};
static struct triple (*s_make)(void) = make;
struct triple apply(struct triple (*f)(int), int k) { return f(k); }
int block_static(void)
{
    static struct triple (*fn)(int) = scaled;
    static struct tag (*tags[2])(void) = {make_tag, make_tag};
    struct triple (*local)(int) = g_scaled;
    return fn(2).c != 6 || tags[1]().x != 'q' || local(1).b != 2;
}
int main(void)
{
    struct holder *h = &g_holder;
    struct triple v = g_make();
    g_scaled = scaled;
    struct triple w = g_scaled(4);
    struct tag t = tag_fn();
    if (v.a != 1 || v.b != 2 || v.c != 3 || w.a != 4 || w.c != 12)
        return 1;
    if (t.x != 'q' || after[0] != 11 || after[1] != 22 || small_fn() != 200)
        return 2;
    if (g_holder.fn(5).c != 15 || h->fn(7).b != 14 || h->tags[1]().x != 'q')
        return 3;
    if (g_table[1](6).b != 12 || s_make().c != 3 || (*g_make)().a != 1)
        return 4;
    if (apply(scaled, 3).c != 9 || apply(g_table[0], 2).a != 2)
        return 5;
    h->tags[0] = make_tag;
    g_table[0] = g_scaled;
    if (g_table[0](8).a != 8 || h->tags[0]().x != 'q')
        return 6;
    return block_static() ? 7 : 0;
}
struct triple scaled(int k)
{
    struct triple s = {k, k * 2, k * 3};
    return s;
}
