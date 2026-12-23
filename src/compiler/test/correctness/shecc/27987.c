// expect: 55
typedef struct {
    int data;
    void *next;
} node_t;

int main() {
    node_t n;
    n.data = 55;
    n.next = 0;
    return n.data;
}
