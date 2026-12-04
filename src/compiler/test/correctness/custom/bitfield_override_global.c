// expect: 12
// A later designator for a bitfield replaces its bits in a global.
struct B { unsigned a : 4, b : 4; };
struct B g = { .a = 15, .a = 1, .b = 7, .b = 2 };
int main(void) { return g.a * 10 + g.b; }
