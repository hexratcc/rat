// expect: 0
int main() {
    int data[10];
    int *p1 = data + 5;
    int *p2 = data + 5;
    return p2 - p1;  /* Same position = 0 */
}
