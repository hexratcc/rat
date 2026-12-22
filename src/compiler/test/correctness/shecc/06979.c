// expect: 13
int main(void) {
    char c[2] = {3, 9};
    typedef char *CP;
    CP q = c;
    return *q + *(q + 1) + 1;
}
