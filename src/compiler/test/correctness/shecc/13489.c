// expect: 7
struct point { int x; int y; };
struct point gpts1[] = { {3, 4} };
int main() {
    return gpts1[0].x + gpts1[0].y; /* 3 + 4 = 7 */
}
