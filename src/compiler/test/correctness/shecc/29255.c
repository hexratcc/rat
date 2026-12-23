// expect: 9
struct flags { unsigned int left : 3; unsigned int right : 3; };
int main(void) {
    struct flags value = {2, 4};
    int old = value.left++;
    return old + value.left + value.right;
}
