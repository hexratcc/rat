// expect: 35
int main() {
    const int value = 35;
    const int *ptr = &value;
    return *ptr;
}
