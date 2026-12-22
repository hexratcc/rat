// expect: 2
typedef union {
    short s;    /* 2 bytes */
    char c;     /* 1 byte */
} size_union_t;

int main() {
    return sizeof(size_union_t);  /* Returns 2 (size of short) */
}
