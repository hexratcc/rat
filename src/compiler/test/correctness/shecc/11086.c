// expect: 3
int main(void) {
    for (int value = 3; value; value = 0)
        return value;
    return 0;
}
