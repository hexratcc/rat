// expect: 9
struct holder { int items[2][2][2]; };
int main(void) {
    return (struct holder){{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}}
        .items[1][0][1] = 9;
}
