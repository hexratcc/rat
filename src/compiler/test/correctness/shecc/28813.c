// expect: 15
typedef int row[2];
row *rows(void) { static row value = {4, 5}; return &value; }
int main(void) {
    int old;
    rows()[0][1] += 2;
    old = rows()[0][1]++;
    return old + rows()[0][1];
}
