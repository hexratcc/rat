// expect: 6
struct flags { unsigned int left : 3; unsigned int right : 3; };
static struct flags value = {2, 4};
int main(void) { return value.left + value.right; }
