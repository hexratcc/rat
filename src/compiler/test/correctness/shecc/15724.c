// expect: 1
typedef void **void_pointer_slot_t;
int main() {
    void *values[2];
    void_pointer_slot_t p = values;
    return (char *)(p + 1) - (char *)values == sizeof(void *);
}
