// expect: 0
typedef int *(*alloc_t)(int);
int value;
int *pick(int ignored) { return &value; }
int main(void) {
    alloc_t callback = pick;
    int *result = callback(0);
    return result != &value;
}
