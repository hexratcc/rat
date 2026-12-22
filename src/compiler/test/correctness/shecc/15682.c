// expect: 1
int main() {
    void *values[2];
    return (char *)(values + 1) - (char *)values == sizeof(void *);
}
