// expect: 60
int main(void) {
    int arr[] = {10, 20, 30, 40, 50};
    int *selected = 1 ? arr : (int[]){1, 2, 3, 4, 5};
    return selected[0] + selected[4];
}
