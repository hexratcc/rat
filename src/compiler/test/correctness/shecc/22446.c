// expect: 15
int three(void) { return 3; }
int main(void) {
    int values[4];
    int (*callback)(void) = three;
    return (callback != !sizeof values) +
           2 * (callback != sizeof(values) - sizeof(values)) +
           4 * ((1 ? callback : !sizeof "ab")() == 3) +
           8 * ((0 ? !sizeof(values[0]) : callback)() == 3);
}
