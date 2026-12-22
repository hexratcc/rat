// expect: 7
struct point { int x; };
struct holder { struct point point; };
int main(void) { return (struct holder){{1}}.point.x = 7; }
