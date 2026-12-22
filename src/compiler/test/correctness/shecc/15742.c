// expect: 1
int main() {
    int *values[3];
    return (values + 2) - (values + 1);
}
