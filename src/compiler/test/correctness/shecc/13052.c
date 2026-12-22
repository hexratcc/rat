// expect: 7
int main(void) {
    int values[2] = {3, 7};
    int *items[1] = {values};
    int **p = items;
    return p[0][1];
}
