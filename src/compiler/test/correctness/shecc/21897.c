// expect: 8
typedef struct {
    int x;
    short y;
} struct_t;

int main() { return sizeof(struct_t); }
