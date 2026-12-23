// expect: 20
int main() {
    short arr[3] = {10, 20, 30};
    short *p = arr;
    p++;
    return *p;
}
