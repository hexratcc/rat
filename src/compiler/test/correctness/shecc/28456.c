// expect: 0
struct inner { char tag; int b; };
struct small { int a; int c; };
struct point { int x, y; };
struct node { int value; struct node *next; };
struct big {
    int a;
    struct inner inner;
    int arr[3];
    int grid[2][3];
    struct point pts[2];
    unsigned flags : 3;
    unsigned more : 5;
    struct node *next;
    long long wide;
    char name[8];
};
typedef union { int value; char bytes[4]; } number_t;
static struct node tail = { 42, 0 };
struct small make_small(int x) { struct small s = { x, x * 2 }; return s; }
number_t make_number(int value) { number_t n; n.value = value; return n; }
struct big make_big(int x) {
    struct big b = { 0 };
    b.a = x;
    b.inner.tag = 'q';
    b.inner.b = x + 1;
    b.arr[0] = 1; b.arr[1] = x * 3; b.arr[2] = 5;
    b.grid[1][0] = 10; b.grid[1][2] = 12;
    b.pts[1].x = 7; b.pts[1].y = 8;
    b.flags = 5; b.more = 17;
    b.next = &tail;
    b.wide = 0x100000003LL;
    b.name[0] = 'h'; b.name[1] = 'i';
    return b;
}
int sum(int a, int b) { return a + b; }
int main(void) {
    int x;
    struct big (*maker)(int) = make_big;
    x = make_small(4).c;
    struct inner in = make_big(9).inner;
    struct point pt = make_big(0).pts[1];
    return x != 8 || make_big(3).a != 3 || make_big(4).inner.b != 5 ||
           make_big(4).inner.tag != 'q' ||
           make_big(2).arr[1] * 10 + make_small(1).a != 61 ||
           make_big(1).grid[1][2] != 12 || *(make_big(1).grid[1] + 2) != 12 ||
           in.b != 10 || in.tag != 'q' || pt.x != 7 || pt.y != 8 ||
           make_big(0).pts[1].y != 8 || make_big(0).flags != 5 ||
           make_big(0).more != 17 || make_big(0).next->value != 42 ||
           make_big(0).wide != 0x100000003LL ||
           sum(make_small(2).a, make_big(5).arr[1]) != 17 ||
           maker(6).arr[1] != 18 || (*maker)(6).inner.b != 7 ||
           -make_small(5).a != -5 || !make_small(0).a != 1 ||
           make_big(0).name[1] != 'i' || *(make_big(0).arr + 2) != 5 ||
           (make_small(3).a ? make_big(2).inner.b : 0) != 3 ||
           (make_number(0x01020304).value & 0xff) != 4 ||
           sizeof(make_big(0).arr) != 3 * sizeof(int) ||
           sizeof make_big(0).grid[1] != 3 * sizeof(int) ||
           sizeof make_small(0).a != sizeof(int);
}
