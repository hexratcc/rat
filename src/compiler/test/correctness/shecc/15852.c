// expect: 150
int main() {
    short value = 150;
    short *ptr = &value;
    return *ptr;
}
