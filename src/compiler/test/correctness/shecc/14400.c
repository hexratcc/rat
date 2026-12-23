// expect: 13
int main(void) {
    int values[1] = {0};
    int *pointer = values;
    return ((values[0])) = 6 + ((*pointer) = 7);
}
