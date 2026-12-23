// expect: 7
struct pair { int left; int right; };
int main(void) {
    struct pair first = {1, 2};
    struct pair second = {3, 4};
    struct pair copied = (first = second);
    return copied.left + copied.right;
}
