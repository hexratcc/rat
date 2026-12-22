// expect: 5
typedef struct { int x; } s_t;
int main() {
    s_t s = {5};
    return s.x;
}
