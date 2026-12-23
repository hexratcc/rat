// expect: 3
enum loop_mode { LOOP_MODE_ZERO };
int main(void) {
    int count = 0;
    for (enum loop_mode mode = LOOP_MODE_ZERO; count < 3; count++)
        count += mode;
    return count;
}
