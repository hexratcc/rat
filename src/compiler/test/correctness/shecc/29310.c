// expect: 7
struct flags { unsigned int left : 3; unsigned int right : 3; };
int main(void) {
    struct flags values[2] = {{1, 2}, {3, 4}};
    return values[1].left + values[1].right;
}
