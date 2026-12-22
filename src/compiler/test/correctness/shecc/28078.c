// expect: 0
void f(int **ap) {
    *ap = 0;  // Should work now
}
int main() {
    return 0;
}
