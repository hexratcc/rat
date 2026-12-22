// expect: 1
int main(void) {
    unsigned char value = 0;
    unsigned char *pointer = &value;
    return *pointer = 257;
}
