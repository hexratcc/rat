// expect: 12
struct block_record { int value; };
int main(void) {
    typedef struct block_record record_alias, *record_pointer;
    record_alias value = { 5 };
    record_pointer pointer = &value;
    pointer->value += 7;
    return value.value;
}
