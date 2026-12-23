// expect: 44
struct ops { int (*fn)(int); int k; };
int twice(int x) { return 2 * x; }
int thrice(int x) { return 3 * x; }
struct ops go = {twice, 1};
struct ops garr[2] = {{twice, 1}, {thrice, 2}};
int main(void) {
    struct ops o = {twice, 1};
    static struct ops so = {thrice, 1};
    struct ops oa[2] = {{twice, 1}, thrice, 2};
    struct ops od = {.k = 3, .fn = twice};
    struct ops oe = {&thrice, 3};
    return o.fn(1) + so.fn(1) + oa[1].fn(1) + od.fn(1) + oe.fn(1) +
           go.fn(1) + garr[1].fn(1) + garr[0].fn(1) + o.k + oa[1].k +
           od.k + 18;
}
