// expect: 4
typedef union {
    int i;      /* 4 bytes */
    char c;     /* 1 byte */
} size_union_t;

int main() {
    return sizeof(size_union_t);  /* Returns 4 (size of int) */
}
