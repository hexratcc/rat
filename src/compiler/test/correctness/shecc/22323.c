// expect: 32
int sizeof_slot_source[2][2][2][2];
int (*sizeof_slot[])[2][2] = { &sizeof_slot_source[0][1] + 1 };
static int sizeof_slot_static = sizeof(*sizeof_slot[0]);
int main(void) {
    int index = 0;
    return sizeof(*sizeof_slot[index++]) + sizeof_slot_static + index;
}
