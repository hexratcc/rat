// expect: 13
int main(void) {
    int first[2] = {3, 4};
    int second[2] = {9, 10};
    int (**rows)[2] = (int (*[])[2]){&first, &second};
    return rows[0][0][1] + rows[1][0][0];
}
