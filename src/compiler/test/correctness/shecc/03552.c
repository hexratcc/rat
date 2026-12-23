// expect: 1
int main(void) {
    unsigned int all_bits = 4294967295U;
    return all_bits >> 31;
}
