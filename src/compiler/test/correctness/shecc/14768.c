// expect: 1
int lt(int *a, int *b) { return a < b; }
int main(void) {
    int *high = (int *) -4, *low = (int *) 16;
    int *mid = (int *) (unsigned long) 0x90000000UL;
    int r = ((int *) -1 < (int *) 0) + (high <= low) + lt(high, low);
    if (high < low || !(mid > low))
        r++;
    return r == 0 && high > low && mid >= low && low < mid;
}
