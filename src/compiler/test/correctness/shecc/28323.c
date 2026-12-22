// expect: 7
struct pair { int left; int right; };
struct pair make_pair(int left, int right) {
    struct pair value = {left, right};
    return value;
}
int main(void) {
    struct pair value = make_pair(3, 4);
    return value.left + value.right;
}
