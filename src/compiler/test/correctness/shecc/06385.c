// expect: 42
struct matrix { int tag; int cells[][2]; };
int main(void) {
    char storage[sizeof(struct matrix) + 16];
    struct matrix *matrix = (struct matrix *)storage;
    matrix->cells[1][1] = 42;
    return matrix->cells[1][1];
}
