// expect: 6
typedef struct wide { char bytes[100]; int count; } *wide_ptr, wide_t;
typedef union mixed { char bytes[50]; int value; } *mixed_ptr;
int main(void) {
    struct wide w;
    union mixed m;
    wide_ptr p = &w;
    p->bytes[99] = 3;
    p->count = 4;
    return (sizeof(struct wide) == 104) + (sizeof(w) == 104) +
           (sizeof(wide_t) == 104) + (sizeof(union mixed) == 52) +
           (sizeof(m) == 52) + (w.bytes[99] + w.count == 7);
}
