// expect: 7
struct point { int x; int y; };
int main(void) { return (struct point){1, 2}.x = 7; }
