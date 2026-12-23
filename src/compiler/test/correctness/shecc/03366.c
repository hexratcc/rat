// expect: 0
struct rec { char c; int v; };
struct holder { int *ip; struct rec *rp; char **cpp; };
int main(void) {
    int arr[4] = {1, 2, 3, 4};
    struct rec recs[2];
    char *strs[2] = {"a", "b"};
    struct holder h = {arr, recs, strs}, *hp = &h;
    int *ips[2] = {arr, arr};
    int *old = ips[0]++;
    h.ip++;
    hp->rp++;
    h.cpp++;
    int *p = arr;
    ++p[0];
    p[1]--;
    ++h.ip;
    if (old != arr || ips[0] != arr + 1 || *h.ip != 3) return 1;
    if (arr[0] != 2 || arr[1] != 1) return 2;
    return h.rp != recs + 1 || hp->cpp != strs + 1;
}
