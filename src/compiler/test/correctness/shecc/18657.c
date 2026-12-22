// expect: 0
struct p { int x, y; };
int f(void) {
    struct p v[] = { [3] = {5, 6} };
    int m[][2] = { [2] = {1, 2} };
    return v[0].x | v[0].y | v[1].x | v[2].y | m[0][0] | m[1][1];
}
void dirty(void) {
    int junk[64];
    for (int i = 0; i < 64; i++)
        junk[i] = 99;
}
int main(void) {
    dirty();
    return f() != 0;
}
