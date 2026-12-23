// expect: 1
int main() {
    int *values[2];
    return (char *)(values + 1) - (char *)values == sizeof(void *);
}
