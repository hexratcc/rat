// expect: 7
struct flags { unsigned int left : 3; unsigned int right : 3; };
int main(void) {
    struct flags value = {2, 4};
    value.left++;
    return value.left + value.right;
}
