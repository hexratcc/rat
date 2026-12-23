// expect: 8
struct holder { int items[2][2]; };
int main(void) {
    return (struct holder){{{1, 2}, {3, 4}}}.items[1][0] += 5;
}
