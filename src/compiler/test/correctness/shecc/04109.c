// expect: 1
typedef long long *wide_pointer;
long long *identity_wide_pointer(long long *value) { return value; }
int main(void) {
    int storage = 0;
    wide_pointer alias = (wide_pointer)&storage;
    return identity_wide_pointer(alias) == alias;
}
