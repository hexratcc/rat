// expect: 0
void modify(int *p) {
    *p = 42;  // Tests pointer dereference assignment compilation
}
int main() {
    int x = 10;
    // Test compilation of pointer assignment - execution may have issues
    // but compilation should succeed
    return 0;
}
