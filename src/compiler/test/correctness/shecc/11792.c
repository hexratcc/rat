// expect: 2
int main(void) {
    int values[4] = {1, 2, 3, 4};
    int *pointer = (int *){values};
    pointer += 2;
    pointer -= 1;
    return *pointer;
}
