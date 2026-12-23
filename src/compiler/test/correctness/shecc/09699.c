// expect: 7
int target;
void set_target(int value) { target = value; }
int main(void) {
    typedef void setter_t(int);
    setter_t *callback = set_target;
    callback(7);
    return target;
}
