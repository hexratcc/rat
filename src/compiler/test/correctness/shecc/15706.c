// expect: 1
int main() {
    void *values[2];
    void **p = values;
    return (char *)(p + 1) - (char *)values == sizeof(void *);
}
