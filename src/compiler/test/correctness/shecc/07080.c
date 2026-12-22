// expect: 8
typedef int *global_pointer_row[2];
int main(void) {
    int first = 3, second = 7;
    global_pointer_row values = { &first, &second };
    return *values[1] + 1;
}
