// expect: 7
struct point { int x; int y; };
struct point gpts2[2] = { {1, 2}, {3, 4}, };
int main() {
    return gpts2[1].x + gpts2[1].y; /* 3 + 4 = 7 */
}
