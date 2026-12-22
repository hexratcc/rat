// expect: 2
int main(void) {
    int values[3] = {1, 2, 3};
    int *pointer = --(int *){&values[2]};
    return *pointer;
}
