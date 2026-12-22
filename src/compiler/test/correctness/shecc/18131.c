// expect: 60
enum { V = 1, P = 2 };
int param_hides(int P) { return P; }
int main(void) {
    int r = param_hides(9);                 /* 9 */
    {
        enum { W = 2 };
        { int W = 3; r += W; }              /* 12 */
        r += W;                             /* 14 */
    }
    {
        int V = 4;
        { enum { V = 6 }; r += V; }         /* 20 */
        r += V;                             /* 24 */
        { static int V = 7; r += V; }       /* 31 */
        { extern int ext; r += ext; }       /* 34 */
    }
    for (int V = 10; V < 11; V++)
        r += V;                             /* 44 */
    {
        typedef int V;
        V value = 15;
        r += value + sizeof(V) - 4;         /* 59 */
    }
    switch (r) {
    case V + 58:
        return r + V;                       /* 60 */
    }
    return 0;
}
int ext = 3;
