// expect: 7
struct global_pair { char tag; int value; };
static struct global_pair internal_pair = {1, 7};
int *internal_value = &internal_pair.value;
int main(void) { return *internal_value; }
