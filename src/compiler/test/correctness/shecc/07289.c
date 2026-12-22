// expect: 7
int main(void) {
    typedef struct Q { int b; } R;
    R r;
    struct Q q2;
    r.b = 3;
    q2.b = 4;
    return r.b + q2.b;
}
