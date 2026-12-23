// expect: 4
int main(void) {
    int for_value = 99;
    for (extern int for_value; for_value == 0; for_value++)
        return for_value + 4;
    return 0;
}
int for_value = 0;
