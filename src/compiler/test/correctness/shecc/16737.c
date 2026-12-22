// expect: 42
typedef struct chunk {
    struct chunk *next, *prev;
    int size;
} chunk_t;

int main() {
    chunk_t c;
    c.size = 42;
    return c.size;
}
