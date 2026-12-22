// expect: 44
struct odd { char a; short b; char c; int d; char e; };
struct wrap { char tag; struct odd in; };
struct odd global;
struct odd id(struct odd value) { return value; }
struct odd pick(struct wrap *w, int i) { return i ? w->in : w[0].in; }
int main(void) {
    struct wrap w = {1, {2, 3, 4, 5, 6}};
    struct wrap *pw = &w;
    struct odd arr[2];
    struct odd *p = arr;
    arr[0] = pw->in;
    p[1] = id(*p);
    global = p[1];
    global.e = 9;
    w.in = global;
    struct odd t = 1 ? pw->in : *p;
    static struct odd s;
    s = pick(pw, 1);
    struct odd u = pick(&w, 0);
    return global.a + global.b + global.c + global.d + w.in.e + arr[1].d +
           s.e + t.b + u.c;
}
