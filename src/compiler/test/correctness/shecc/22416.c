// expect: 4
int main() {
    int a = 5, b = 10;
    return sizeof(a > b ? a : b);
}
