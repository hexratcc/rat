// expect: 7
int main(void) {
    for (typedef int *(*rows_t)[2]; sizeof(rows_t) == sizeof(int *); ) {
        int first = 3, second = 7;
        int *data[1][2] = { { &first, &second } };
        rows_t p = data;
        return *p[0][1];
    }
}
