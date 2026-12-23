// expect: 0
int global_pointer_slot_rows[2][2] = {{1, 2}, {3, 4}};
int (*global_pointer_slots[3])[2] = {
    global_pointer_slot_rows, global_pointer_slot_rows + 1,
    global_pointer_slot_rows
};
int (**global_pointer_slot_rows_view)[2] = global_pointer_slots;
int main(void) {
    return global_pointer_slot_rows_view[1][0][1] != 4 ||
           global_pointer_slot_rows_view[2][1][0] != 3;
}
