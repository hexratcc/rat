// expect: 1
typedef struct { int x, y; char c; } *PA, A;
typedef PA *PPA;
typedef struct T { int x, y; char c; } *TP;
typedef struct { int x, y; char c; } B, *PB;
typedef int **PP;
A arr[3];
B brr[3];
struct T trr[3];
int main(void) {
    typedef struct { char b[5]; int z; } *LP;
    LP lp = 0;
    PA pa = arr, pa2 = arr;
    PPA ppa = &pa;
    TP tp = trr;
    PB pb = brr;
    int v = 0, *vp = &v, *vq = &v;
    PP pp = &vp;
    int r = (sizeof(*pa) == sizeof(A)) + (sizeof pa[0] == sizeof(A)) * 2 +
            (sizeof(*pa).c == 1) * 4 + (sizeof **ppa == sizeof(A)) * 8 +
            (sizeof *lp == 3 * sizeof(int)) * 16;
    pa++;
    ++pa2;
    tp++;
    pb--;
    pb += 2;
    pp++;
    r += ((pa - arr) == 1 && pa2 == pa) * 32;
    r += ((char *) pa - (char *) arr == sizeof(A)) * 64;
    r += (tp - trr == 1 && pb - brr == 1) * 128;
    r += ((char *) (lp + 1) - (char *) lp == 3 * sizeof(int)) * 256;
    r += ((char *) pp - (char *) &vp == sizeof(int *)) * 512;
    (void) vq;
    return r == 1023;
}
