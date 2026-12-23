// expect: 0
int repeated_slot_rows[2][2] = {
    {2, 5}, {3, 7}
};
int (*repeated_slot_planes[])[2] = {
    repeated_slot_rows, repeated_slot_rows + 1, repeated_slot_rows
};
int main(void) {
    return repeated_slot_planes[2][1][0] != 3;
}
