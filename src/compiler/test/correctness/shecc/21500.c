// expect: 12
int main() {
    int val = 12;
    const void *ptr = &val;
    const int *iptr = ptr;
    return *iptr;
}
