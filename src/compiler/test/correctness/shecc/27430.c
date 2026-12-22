// expect: 50
typedef union {
    int value;
    char byte;
} nested_union_t;

typedef struct {
    int id;
    nested_union_t data;
} container_t;

int main() {
    container_t c;
    c.id = 10;
    c.data.value = 40;
    return c.id + c.data.value;  /* Returns 50 */
}
