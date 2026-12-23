// expect: 13
int main(void) {
    typedef enum E { A, B = 7 } EE;
    EE e = B;
    typedef enum { C = 2 } const CE;
    CE c = C;
    typedef volatile enum E VE;
    VE v = A;
    typedef enum E *EP;
    EP q = &e;
    int got = *q;
    enum E again = got;
    return again + c + v + sizeof(EE);
}
