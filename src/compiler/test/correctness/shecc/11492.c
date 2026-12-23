// expect: 42
int main() {
    char c = -5;
    short s = -1000;
    int ci = c;
    int si = s;
    if (ci != -5)
        return 1;
    if (si != -1000)
        return 2;
    if (c >= 0)
        return 3;
    if (s >= 0)
        return 4;
    return 42;
}
