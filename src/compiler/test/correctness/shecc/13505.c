// expect: 9
typedef struct { int x; int y; } point_t;
point_t gpts3[] = { {4, 5} };
int main() {
    return gpts3[0].x + gpts3[0].y; /* 4 + 5 = 9 */
}
