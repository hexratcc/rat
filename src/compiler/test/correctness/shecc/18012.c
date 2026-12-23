// expect: 16
static int parenthesized_items[3];
static int parenthesized_size = sizeof(1) + sizeof(parenthesized_items);
int main(void) { return parenthesized_size; }
