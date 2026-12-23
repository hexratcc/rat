// expect: 5
struct flags { unsigned int left : 3; unsigned int right : 3; };
static struct flags value = {.left = 7, .right = 3, .left = 2};
int main(void) { return value.left + value.right; }
