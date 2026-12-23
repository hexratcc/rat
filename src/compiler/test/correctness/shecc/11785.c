// expect: 2
int main(void) {
    int values[4] = {1, 2, 3, 4};
    int *pointer = ((int *){&values[3]} -= 2);
    return *pointer;
}
