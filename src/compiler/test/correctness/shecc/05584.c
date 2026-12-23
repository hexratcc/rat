// expect: 2
int main(void) {
    return (((unsigned int)-1) >> 31) +
           (((unsigned short)-1) >> 15);
}
