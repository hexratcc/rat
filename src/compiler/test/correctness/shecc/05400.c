// expect: 0
int g = 1;
int read_g(void) { return g; }
int main(void) {
    g = g;
    if (g != 1)
        return 1;
    g = 5;
    g = g;
    return g != 5 || read_g() != 5;
}
