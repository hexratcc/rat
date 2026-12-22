// expect: 9
int target;
void set_target(int value) { target = value; }
int main(void) {
    typedef void (**slots_t[2][2][2])(int);
    void (*callback)(int) = set_target;
    slots_t slots = {{{0, 0}, {0, 0}}, {{0, &callback}, {0, 0}}};
    (*slots[1][0][1])(9);
    return target;
}
