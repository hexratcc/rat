// expect: 7
struct pair { int left; int right; };
int main(void) {
    struct pair first = {1, 2};
    struct pair second = {3, 4};
    (first = second);
    return first.left + first.right;
}
