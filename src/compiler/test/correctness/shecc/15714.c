// expect: 1
typedef void **void_pointer_slot_t;
int main() {
    void *values[2];
    void_pointer_slot_t p = values;
    p += 1;
    return (char *)p - (char *)values == sizeof(void *);
}
