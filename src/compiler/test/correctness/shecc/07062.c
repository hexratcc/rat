// expect: 8
int main(void) {
    typedef int *(*rows_t)[2];
    int first = 3, second = 7;
    int *data[1][2] = { { &first, &second } };
    rows_t p = data;
    return *p[0][1] + 1;
}
