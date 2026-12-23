// expect: 60
struct S { int a; };
enum E { E2 = 2 };
typedef volatile int VI;
typedef int volatile VI2;
typedef const volatile int CVI;
typedef VI VI3;
typedef struct S volatile VS;
typedef volatile struct S VS2;
typedef struct { int a; } const CR;
typedef struct T { int a; } volatile VT;
typedef enum { E4 = 4 } volatile VE;
typedef int *P;
typedef P restrict RP;
struct S volatile vs;
extern volatile struct S vs;
union U { int a; } volatile vu;
extern volatile union U vu;
enum E volatile ve = E2;
extern volatile enum E ve;
int volatile vi = 1;
extern VI vi;
VI2 vi2 = 2;
extern volatile int vi2;
VI3 vi3 = 3;
extern volatile int vi3;
VS vrec;
extern struct S volatile vrec;
VS2 vrec2;
extern VS vrec2;
struct S const cs = {5};
int main(void)
{
    extern struct S volatile vrec;
    struct S volatile ls, *lp = &ls;
    struct R { int a; } volatile const lr = {6};
    enum E const le = E2;
    CR cr = {7};
    struct T t = {1};
    VT vt = {8};
    VE e = E4;
    CVI cv = 9;
    int x = 3;
    RP rp = &x;
    typedef struct S const LCS;
    LCS lcs = {2};
    t.a = 2;
    vs.a = 1;
    vu.a = 2;
    vrec.a = 3;
    vrec2.a = 4;
    ls.a = 1;
    return vs.a + vu.a + ve + vi + vi2 + vi3 + vrec.a + vrec2.a + cs.a +
           lp->a + lr.a + le + cr.a + t.a + vt.a + e + cv + *rp + lcs.a - 7;
}
