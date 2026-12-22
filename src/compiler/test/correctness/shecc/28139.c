// expect: 0
void set_nested(int ***ptr) {
    ***ptr = 99;  // Triple pointer dereference assignment
}
int main() {
    // Test compilation of nested pointer assignments
    return 0;
}
