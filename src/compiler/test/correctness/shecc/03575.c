// expect: 2
int main(void) {
    unsigned char byte = 1;
    unsigned short half = 1;
    return (-byte == -1) + (-half == -1);
}
