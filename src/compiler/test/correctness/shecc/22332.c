// expect: 16
int sizeof_repeated_slot_source[2][2];
int (*sizeof_repeated_slots[])[2] = {
    sizeof_repeated_slot_source, sizeof_repeated_slot_source
};
static int sizeof_repeated_slot_static = sizeof(*sizeof_repeated_slots[1]);
int main(void) {
    int index = 1;
    return sizeof(*sizeof_repeated_slots[index++]) +
           sizeof_repeated_slot_static + index - 1;
}
