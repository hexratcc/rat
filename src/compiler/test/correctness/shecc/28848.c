// expect: 6
typedef int (*row[2])(int);
int increment(int value) { return value + 1; }
int add_two(int value) { return value + 2; }
static int (*callback_storage[2])(int) = {increment, add_two};
row *callbacks(void) {
    return &callback_storage;
}
int main(void) { return callbacks()[0][1](4); }
