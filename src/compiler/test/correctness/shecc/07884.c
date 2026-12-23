// expect: 7
int x = 5, y = 7;
int *slots[2][2];
int main(void) {
    slots[1][0] = &x;
    slots[1][1] = &y;
    int **row = slots[1];
    return *row[1] == *slots[1][1] && row + 1 == slots[1] + 1 ? *slots[1][1] : 0;
}
