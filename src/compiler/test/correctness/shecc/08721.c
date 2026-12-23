// expect: 8
int main(void) {
    for (typedef int loop_count, *loop_pointer;
         sizeof(loop_count) == sizeof(int); sizeof(loop_pointer)) {
        loop_count value = 8;
        loop_pointer pointer = &value;
        return *pointer;
    }
}
