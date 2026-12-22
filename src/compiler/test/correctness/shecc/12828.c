// expect: 25
struct pair { int first; int second; };
int consume(int a, int b, int c, int d, int e, int f, struct pair value) {
    return a + b + c + d + e + f + value.first + value.second;
}
int main(void) {
    struct pair value = {7, 8};
    return consume(1, 2, 3, 4, 0, 0, value);
}
