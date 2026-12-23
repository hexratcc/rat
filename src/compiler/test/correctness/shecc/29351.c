// expect: 7
struct flags { unsigned int left : 3; unsigned int right : 3; };
static struct flags values[2] = {{1, 2}, {.left = 3, .right = 4}};
int main(void) { return values[1].left + values[1].right; }
