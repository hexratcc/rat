// expect: 0
int main(void) {
    int (**slot)(int) = 0;
    slot = 0;
    return slot != 0;
}
