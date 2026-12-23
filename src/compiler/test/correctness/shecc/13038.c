// expect: 1
int main(void) {
    int (**rows)[2] = (int (*[])[2]){0, 0};
    return rows[0] == 0 && rows[1] == 0;
}
