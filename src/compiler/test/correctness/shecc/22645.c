// expect: 20
enum E { A, B = 5 };
typedef enum E EE;
typedef enum E *EP;
typedef enum E const CE;
typedef enum { C = 3 } CA[2];
typedef enum F { D = 1 } volatile VF;
EE e = B;
CE ce = A;
CA arr = { C, D };
int main(void) {
    EP p = &e;
    VF v = D;
    enum F w = v;
    typedef enum E LE;
    LE le = B;
    return *p + ce + arr[0] + sizeof(CA) / sizeof(int) + w + le + (int) sizeof(EE);
}
