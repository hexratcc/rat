// expect: 25
int main() {
    const int value = 25;
    const int *ptr = &value;
    return *ptr;
}
