// expect: 0
void assign_values(int *a, int *b, int *c) {
    *a = 5;  // Multiple pointer dereference assignments
    *b = 4;
    *c = 6;
}
int main() {
    // Test compilation success for multiple pointer assignments
    return 0;
}
