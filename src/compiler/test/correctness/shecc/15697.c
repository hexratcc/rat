// expect: 1
int main() {
    void *values[2];
    void **p = values;
    p += 1;
    return (char *)p - (char *)values == sizeof(void *);
}
