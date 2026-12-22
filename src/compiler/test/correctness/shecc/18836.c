// expect: 17
struct node;
union payload;
typedef struct deferred deferred_t;
static struct node *head;
static union payload *slot;
static deferred_t *deferred;
struct node { struct node *next; int value; };
union payload { int number; char bytes[4]; };
int local_forward(void) {
    struct local;
    struct local *ptr = 0;
    return !ptr;
}
int main(void) {
    struct node value;
    union payload data;
    value.next = 0;
    value.value = 7;
    data.number = 9;
    head = &value;
    slot = &data;
    return head->value + slot->number + local_forward();
}
