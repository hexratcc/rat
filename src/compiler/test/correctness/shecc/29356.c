// expect: 72
struct message { char *text; unsigned int code : 4; };
static struct message value = {"hello", 7};
int main(void) { return value.text[0] + value.code - 39; }
