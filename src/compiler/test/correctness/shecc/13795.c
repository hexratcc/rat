// expect: 30
int pick(int a, int b, int c, int d, int e, int f, int g) {
    int selected;
    int hold = g;
    if (a)
        selected = b;
    else
        selected = c;
    return a + b + c + d + e + f + hold + selected;
}

int main() {
    return pick(1, 2, 3, 4, 5, 6, 7);
}
