// expect: 3
int main(void) {
    enum local_loop_mode { LOCAL_LOOP_MODE_ZERO };
    int count = 0;
    for (enum local_loop_mode mode = LOCAL_LOOP_MODE_ZERO; count < 3; count++)
        count += mode;
    return count;
}
