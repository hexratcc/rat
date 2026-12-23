// expect: 7
int target;
void set_target(int value) { target = value; }
int main(void) {
    typedef void (**slots_t[2])(int);
    void (*callback)(int) = set_target;
    slots_t slots = {&callback, &callback};
    (*slots[1])(7);
    return target;
}
