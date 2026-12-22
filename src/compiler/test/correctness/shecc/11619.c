// expect: 8
typedef struct { char name[32]; int a; } named_t;
typedef struct { char tag[4]; int a; } tagged_t;
typedef struct { int m[2][2]; int b; } matrix_t;
typedef struct { int *p[2]; int c; } slots_t;
typedef union { char buf[4]; int x; } bytes_t;
int first = 5, second = 6;
tagged_t global_tagged = {1, 2, 3, 4, 5};
static slots_t global_slots = {&first, &second, 7};
int main(void) {
    named_t zero = {0};
    tagged_t tagged = {1, 2};
    matrix_t matrix = {1, 2, 3, 4, 5};
    bytes_t bytes = {1, 2};
    int r = zero.name[0] == 0 && zero.a == 0;
    r += tagged.tag[1] == 2 && tagged.tag[2] == 0 && tagged.a == 0;
    r += matrix.m[1][1] == 4 && matrix.b == 5;
    r += bytes.buf[0] == 1 && bytes.buf[1] == 2;
    r += global_tagged.tag[3] == 4 && global_tagged.a == 5;
    r += *global_slots.p[1] == 6 && global_slots.c == 7;
    zero.a = 2;
    return r + zero.a;
}
