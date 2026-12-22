// expect: 3
int main(void) {
    int x = 1;
    typedef int *IP, **IPP;
    typedef int *const CPP, *NP;
    typedef const IP CIP, *PCIP;
    IP p = &x;
    IPP q = &p;
    NP n = &x;
    CIP c = &x;
    PCIP pc = &c;
    **q = 2;
    n = p;
    *c += 1;
    return **pc;
}
