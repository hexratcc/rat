// expect: 6
int main(void) {
    typedef int pair_t[2];
    pair_t pair = { 6, 7 };
    pair[0] = pair[0] + 1;
    return pair[0] + pair[1] - sizeof(pair_t);
}
