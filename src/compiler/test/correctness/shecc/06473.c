// expect: 0
typedef struct rec { char c; int v; } *rptr;
struct rec grecs[2];
rptr grps[2] = {grecs, grecs + 1};
rptr gp = grecs + 1;
struct holder { rptr p; int n; } gh = {grecs, 5};
int main(void)
{
    struct rec recs[2];
    rptr rps[2] = {recs, recs + 1};
    rptr p = recs;
    struct holder h = {recs + 1, 7};
    rptr one[] = {0, recs};
    p->v = 3;
    rps[1]->v = 4;
    if (grps[0] != grecs || grps[1] != grecs + 1 || gp != grecs + 1) return 1;
    if (rps[0] != recs || rps[1] != recs + 1) return 2;
    if (gh.p != grecs || gh.n != 5 || h.p != recs + 1 || h.n != 7) return 3;
    if (sizeof one != 2 * sizeof(rptr) || one[1] != recs) return 4;
    if (sizeof(*p) != sizeof(struct rec) || recs[0].v != 3) return 5;
    return h.p->v != 4;
}
