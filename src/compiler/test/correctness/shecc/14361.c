// expect: 1
struct value { unsigned char byte; };
int main(void) {
    struct value value = {0};
    return value.byte = 257;
}
