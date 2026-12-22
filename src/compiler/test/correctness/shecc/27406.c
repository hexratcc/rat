// expect: 8
typedef union {
    char bytes[5];
    int value;
} padded_union_t;
int main(void) { return sizeof(padded_union_t); }
