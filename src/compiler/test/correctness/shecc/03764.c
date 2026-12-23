// expect: 3
long long identity(long long value) { return value; }
unsigned long long uidentity(unsigned long long value) { return value; }
int main(void) {
    long long signed_value = 1000;
    unsigned long long unsigned_value = 2000U;
    return (sizeof(signed_value) == 8) +
           (identity(signed_value) == 1000) +
           (uidentity(unsigned_value) == 2000U);
}
