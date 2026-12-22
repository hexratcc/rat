// expect: 0
int g;
int seen(int v) { return g * 10 + v; }
int main(void) {
    int x = 7, y = 0, z = 3, w;
    if (!((x-- == 7 && x == 6) ? 1 : 0)) return 1;
    0 && y++;
    1 || y++;
    w = y ? y++ : 5;
    if (y != 0 || w != 5) return 2;
    if ((z++ || z) != 1 || (z++ ? z : 0) != 5) return 3;
    g = 1;
    if (seen(g++) != 21) return 4;
    return 0;
}
