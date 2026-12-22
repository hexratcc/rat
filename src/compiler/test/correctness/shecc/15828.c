// expect: 13
int main() {
    int vals[30];
    int *a = vals;
    int *b = vals + 5;
    int *c = vals + 9;
    int *d = vals + 15;
    return (d - a) - (c - b) + 2;  /* (15-0) - (9-5) + 2 = 15 - 4 + 2 = 13 */
}
