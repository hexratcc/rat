// expect: 30
struct continued_array { int items[4]; int tail; } global_continue =
    {.items[1] = 4, 5, 6};
int main(void) {
    struct continued_array local_continue = {.items[2] = 7, 8};
    return global_continue.items[0] + global_continue.items[1] +
           global_continue.items[2] + global_continue.items[3] +
           global_continue.tail + local_continue.items[2] +
           local_continue.items[3] + local_continue.tail;
}
