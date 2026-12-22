// expect: 7
struct flags { unsigned int left : 3; unsigned int right : 3; };
int main(void) {
    struct flags value = {0};
    value.left = 2;
    value.right = 4;
    value.left += 1;
    return value.left + value.right;
}
