// expect: 0
int main(void) {
    typedef int (**slot_t)(int);
    typedef slot_t slot_alias_t;
    return sizeof(slot_t) != sizeof(void *) ||
           sizeof(slot_alias_t) != sizeof(void *);
}
