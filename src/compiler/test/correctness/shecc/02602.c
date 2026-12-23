// expect: 31
volatile int global_slot;
void write_volatile(volatile int *slot, int value) { *slot = value; }
int bump_volatile(volatile int *slot) {
    int before = *slot;
    *slot = before + 1;
    return *slot;
}
int main(void) {
    volatile int local_slot = 3;
    write_volatile(&local_slot, 9);
    write_volatile(&global_slot, 20);
    return (bump_volatile(&local_slot) == 10) +
           2 * (local_slot == 10) +
           4 * (bump_volatile(&global_slot) == 21) +
           8 * (global_slot == 21) +
           16 * (((volatile int *) &local_slot) == &local_slot);
}
