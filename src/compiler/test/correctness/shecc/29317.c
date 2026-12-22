// expect: 3
struct flags { _Bool left : 1; _Bool right : 1; _Bool third : 1; };
int main(void) {
    struct flags value = {0};
    value.left = 9;
    value.right = 1;
    return value.left + value.right + (sizeof(struct flags) == 1 ? 1 : 0);
}
