// expect: 6
typedef int* int_ptr;
int main() {
    int data[15];
    int_ptr p1 = data + 2;
    int_ptr p2 = data + 8;
    return p2 - p1;  /* Typedef pointer difference: 8 - 2 = 6 */
}
