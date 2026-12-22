// expect: 1
typedef void *void_pointer_t;
int main() {
    void_pointer_t values[2];
    return (char *)(values + 1) - (char *)values == sizeof(void *);
}
