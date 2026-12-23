// expect: 13
volatile int global_counter = 11, global_limit = 1;
int increment_volatile(volatile int *counter) { *counter += 1; return *counter; }
int main(void) {
    volatile int local_counter = 12, local_limit = 1;
    for (volatile int count = 0, limit = global_limit; count < limit; count++)
        global_counter += count;
    return increment_volatile(&local_counter) + local_limit - 1;
}
