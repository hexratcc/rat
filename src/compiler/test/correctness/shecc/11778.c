// expect: 3
int main(void) {
    int values[4] = {1, 2, 3, 4};
    int *pointer = ((int *){values} += 2);
    return *pointer;
}
