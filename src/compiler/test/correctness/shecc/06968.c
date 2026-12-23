// expect: 8
int main(void) { int e = 7; typedef int *EP; EP q = &e; return *q + 1; }
