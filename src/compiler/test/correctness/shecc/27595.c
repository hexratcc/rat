// expect: 88
typedef union {
    int value;
    char byte;
} inner_union_t;

typedef struct {
    int id;
    inner_union_t data;
} named_union_container_t;

int main() {
    named_union_container_t c;
    c.id = 8;
    c.data.value = 80;
    return c.id + c.data.value;  /* Returns 88 */
}
