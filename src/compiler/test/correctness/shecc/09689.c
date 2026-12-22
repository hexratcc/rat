// expect: 7
int target;
void set_target(int value) { target = value; }
int main(void) {
    typedef void (*setter_t)(int);
    setter_t setter = set_target;
    setter(7);
    return target;
}
