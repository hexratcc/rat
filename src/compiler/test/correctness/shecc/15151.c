// expect: 7
int main(void) {
    int values[3] = {1, 2, 3};
    int *pointer = values;
    *++pointer = 7;
    return values[1];
}
