// expect: 3
struct S { int a; };
struct S g = {3};
int main(void) { typedef struct S ST; extern ST g; return g.a; }
