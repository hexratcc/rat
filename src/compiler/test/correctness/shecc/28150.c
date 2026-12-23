// expect: 0
void complex_assign(int *ptr) {
    *ptr = *ptr + 42;  // Dereference on both sides
    *ptr = (*ptr * 2) + 1;  // Complex arithmetic
}
int main() {
    // Test compilation of complex pointer assignments
    return 0;
}
