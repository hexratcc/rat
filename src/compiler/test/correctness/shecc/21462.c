// expect: 99
struct Point {
    int x;
    int y;
};
int main() {
    struct Point p = {99, 100};
    const int val = p.x;
    return val;
}
