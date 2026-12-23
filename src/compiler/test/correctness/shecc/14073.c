// expect: 3
int count(void) {
    int n = 0;
    do {
        n++;
        if (n == 3)
            break;
    } while (1);
    return n;
}
int main(void) { return count(); }
