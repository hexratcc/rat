// expect: 2
int main(void) {
    return (sizeof(long long) == 8) +
           (sizeof(unsigned long long) == 8);
}
