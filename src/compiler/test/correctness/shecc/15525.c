// expect: 9
int main(void) {
    int first = 4, second = 9;
    int *values[2] = {&first, &second};
    values[0] = &second;
    return *values[0];
}
