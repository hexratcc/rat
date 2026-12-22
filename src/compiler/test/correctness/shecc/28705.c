// expect: 4
typedef int *row[2];
static int second = 4;
row *pointers(void) {
    static int first = 3;
    static row value = {&first, &second};
    return &value;
}
int main(void) { return pointers()[0][1] == &second ? 4 : 0; }
