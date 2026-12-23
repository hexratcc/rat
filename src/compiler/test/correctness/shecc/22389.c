// expect: 4
int main() {
    int x = 100;
    int *p = &x;
    int **pp = &p;
    return sizeof(**pp);
}
