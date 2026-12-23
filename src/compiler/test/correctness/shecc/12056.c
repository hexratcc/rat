// expect: 7
struct holder { int items[2]; };
int main(void) { return (struct holder){{1, 2}}.items[1] = 7; }
