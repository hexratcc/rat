// expect: 0
void bump(long long *p) { *p += 1; }
int main(void) {
    long long v = 0x1122334455667788LL;
    long long *p = &v;
    *p += 1;
    bump(&v);
    return v != 0x112233445566778aLL;
}
