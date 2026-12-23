// expect: 30
typedef struct { int a; int b; int c; } data_t;
int main() {
    data_t d = {10, 20, 30};
    return d.c;
}
