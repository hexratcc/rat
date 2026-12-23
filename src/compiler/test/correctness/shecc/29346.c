// expect: 2
struct flags { int signed_value : 4; unsigned int narrow : 3; };
static struct flags value = {-3, 9};
int main(void) { return value.signed_value + value.narrow + 4; }
