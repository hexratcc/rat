// expect: 37
struct flags {
    unsigned int low : 3;
    unsigned int high : 5;
    int signed_value : 4;
    unsigned int : 0;
    unsigned int tail : 1;
};
int main(void) {
    struct flags value = {0};
    value.low = 7;
    value.high = 31;
    value.signed_value = -3;
    value.tail = 1;
    return value.low + value.high + value.signed_value + value.tail +
           (sizeof(struct flags) == 8 ? 1 : 0);
}
