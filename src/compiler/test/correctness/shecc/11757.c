// expect: 9
int main(void) {
    int first = 3, second = 9;
    int *pointer = (int *){&first} = &second;
    return *pointer;
}
