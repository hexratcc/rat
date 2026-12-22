// expect: 0
typedef int *iptr;
typedef struct rec { char c; int v; } *rptr;
typedef iptr *ipptr;
struct rows { int (*row)[3]; iptr ip; };
int main(void)
{
    int arr[4] = {1, 2, 3, 4};
    struct rec recs[2];
    int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
    iptr ips[2] = {arr, arr};
    rptr rps[2];
    rps[0] = recs;
    rps[1] = recs;
    ipptr ipps[1] = {ips};
    int (*pas[2])[3] = {m, m};
    struct rows r = {m, arr}, *rp = &r;
    iptr *old = ipps[0]++;
    ips[0]++;
    ++ips[1];
    ips[1]--;
    rps[1]++;
    pas[0]++;
    --pas[1];
    ++pas[1];
    int (*prev)[3] = pas[1]++;
    r.row++;
    rp->ip++;
    ++r.ip;
    if (ips[0] != arr + 1 || ips[1] != arr || *ips[0] != 2) return 1;
    if (rps[1] != recs + 1 || ipps[0] != ips + 1 || old != ips) return 2;
    if (pas[0] != m + 1 || prev != m || pas[1] != m + 1)
        return 3;
    if (r.row != m + 1 || (*r.row)[0] != 4 || r.ip != arr + 2) return 4;
    return 0;
}
