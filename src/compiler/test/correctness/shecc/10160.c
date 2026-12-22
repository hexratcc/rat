// expect: 7
int target;
void set_target(int value) { target = value; }
int main(void) {
    void (*callback)(int) = set_target;
    void (**slot)(int) = &callback;
    (*slot)(7);
    return target;
}
