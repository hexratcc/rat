// expect: 4
struct forward_record;
int main(void) {
    typedef struct forward_record *forward_pointer;
    forward_pointer pointer = 0;
    return pointer == 0 ? 4 : 0;
}
