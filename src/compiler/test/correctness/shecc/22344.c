// expect: 9
int main(void) {
    int sizeof_automatic_slot_source[2][2];
    int (*sizeof_automatic_slots[])[2] = {
        sizeof_automatic_slot_source, sizeof_automatic_slot_source
    };
    int index = 1;
    return sizeof(*sizeof_automatic_slots[index++]) + index;
}
