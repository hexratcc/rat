// expect: 0
int top_two(int x) { return x >> 30; }
unsigned int top_two_unsigned(unsigned int x) { return x >> 30; }
int main(void) {
    return top_two(0xe231fffab478ULL) != -1 ||
           top_two_unsigned(0xe231fffab478ULL) != 3;
}
