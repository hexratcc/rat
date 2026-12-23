// expect: 1
struct point { int x; };
int main(void) { return (struct point){1}.x++; }
