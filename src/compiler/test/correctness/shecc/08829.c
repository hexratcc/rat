// expect: 120
int main(void) {
    int values[2][2][3][2] = {0};
    typedef int (*hyper_pointer_t)[2][2][3][2];
    hyper_pointer_t pointer = &values;
    (*pointer)[1][1][2][1] = 24;
    return sizeof(*pointer) + (*pointer)[1][1][2][1];
}
