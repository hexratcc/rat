// expect: 9
int target;
void set_target(int value) { target = value; }
int main(void) {
    typedef void (**row_t[2])(int);
    typedef row_t grid_t[2];
    void (*callback)(int) = set_target;
    grid_t slots = {{0, 0}, {0, &callback}};
    (*slots[1][1])(9);
    return target;
}
