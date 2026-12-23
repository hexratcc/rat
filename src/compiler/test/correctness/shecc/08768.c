// expect: 17
int main(void) {
    typedef unsigned long count_t, *count_p;
    count_t value = 17;
    count_p pointer = &value;
    return *pointer;
}
