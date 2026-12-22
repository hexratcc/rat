// expect: 0
typedef _Bool bool_alias;
struct flags { bool_alias value : 1; };
static struct flags value = {2};
int main(void) { return value.value != 1; }
