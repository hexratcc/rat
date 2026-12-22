// expect: 7
struct row { int values[2][3]; };
struct rows { struct row *slots[2]; int tail; };
static struct row first_row, second_row;
static struct rows global_rows = {&first_row, &second_row, 4};
int main(void) {
    struct rows local_rows = {&second_row};
    return (global_rows.slots[0] == &first_row) +
           2 * (global_rows.slots[1] == &second_row) +
           (local_rows.slots[0] == &second_row) + global_rows.tail - 1;
}
