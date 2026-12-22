// expect: -28
// output:
int main() {
    int i = 23;
    unsigned char c = 3;

    return ~i + ~c;
}
