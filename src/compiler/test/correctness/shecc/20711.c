// expect: 0
#define NULL_ALT 0
enum { ZERO };
int *g1 = 0, *g2 = (void *) 0, *g3 = 1 - 1, *g4 = NULL_ALT;
char *g5 = ZERO;
int *ret0(void) { return 0; }
void take(int *p, char *q) {}
int main(void) {
    int x = 3;
    int *p = 0, *q = (int *) 7, *r = &x, *s = (void *) 0, *t = ZERO;
    char *u = '\0';
    int arr[2] = {5, 6};
    int *ap = x ? arr : 0;
    p = 0;
    p = 2 - 2;
    q = x ? &x : (void *) 0;
    if (*(x ? ap : arr) != 5 || *((x ? ap : arr) + 1) != 6)
        return 99;
    take(0, 0);
    take((int *) 0, (char *) 0);
    int *(cl) = (int *){0};
    return (ret0() != 0) + (p != 0) + (*q != 3) + (*r != 3) + (s != 0) +
           (t != 0) + (u != 0) + (g1 != 0) + (g2 != 0) + (g3 != 0) +
           (g4 != 0) + (g5 != 0) + (cl != 0);
}
