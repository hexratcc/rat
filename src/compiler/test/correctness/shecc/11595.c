// expect: 40
int struct_value(void) {
    static struct pair { int left; int right; } saved = {3, 4};
    saved.left++;
    return saved.left + saved.right;
}
int union_value(void) {
    static union payload { int number; char bytes[4]; } saved = {5};
    saved.number++;
    return saved.number;
}
int array_value(void) {
    static struct point { int x; int y; } points[2] = {{1, 2}, {3, 4}};
    return points[0].x + points[0].y + points[1].x + points[1].y;
}
int main(void) {
    return struct_value() + struct_value() + union_value() + union_value() +
           array_value();
}
