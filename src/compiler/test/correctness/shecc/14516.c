// expect: 0
union two_words { int a[2]; };
typedef struct { int x; int y; } anon_pair;
int take_union(int k, union two_words u, int m) {
    return k * 100 + u.a[0] * 10 + u.a[1] + m * 1000;
}
int take_anon(int k, anon_pair p, int m) {
    return k * 100 + p.x * 10 + p.y + m * 1000;
}
int main(void) {
    union two_words u;
    anon_pair p;
    u.a[0] = 3;
    u.a[1] = 4;
    p.x = 5;
    p.y = 6;
    return take_union(1, u, 2) != 2134 || take_anon(1, p, 2) != 2156;
}
