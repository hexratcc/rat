// expect: 65
int main(void) {
    int a[3] = {5, 6, 7};
    typedef int *EP;
    EP q = a;
    return q[0] + *(q + 1) * 10 + (q + 2)[0] * 100 - 700;
}
