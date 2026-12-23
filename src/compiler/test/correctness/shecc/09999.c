// expect: 7
int target;
void set_target(int value) { target = value; }
int main(void) {
    typedef void (**slot_t)(int);
    void (*callback)(int) = set_target;
    slot_t slot = &callback;
    (*slot)(7);
    return target;
}
