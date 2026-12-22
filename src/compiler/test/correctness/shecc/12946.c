// expect: 78
struct M { int v; };
struct M m0 = {7};
struct M *mp = &m0;
struct M *(*gmpp) = &mp;
int gx = 5;
int (*gp) = &gx, (**gppp) = &gp;
int *const (*gcp) = &gp;
typedef int (*int_ptr), *(**int_ptr_ptr);
struct holder { int (*m); int (**mm); struct M *(*self); };
int sum(int (*q), int (**qq), int *(*rows)[2]) { return *q + **qq + *(*rows)[1]; }
int main(void) {
    int x = 3, y = 4;
    int (*p) = &x, (*q) = &y;
    int (**pp) = &p;
    int (*arr[2]) = {&x, &y};
    int *rows[2] = {&y, &x};
    int *(*rp)[2] = &rows;
    int_ptr ip = &y;
    int_ptr_ptr ipp = &pp;
    struct M *(*mpp) = &mp;
    struct holder h;
    h.m = &x;
    h.mm = &p;
    h.self = &mp;
    return *p + *q + **pp + *arr[1] + *(*rp)[0] + *(*rp)[1] + (*mpp)->v +
           (*gmpp)->v + *gp + **gppp + **gcp + *h.m + **h.mm +
           (*h.self)->v + sum(ip, pp, rp) + ***ipp +
           (sizeof(arr) == 2 * sizeof(int *)) + (sizeof(*rp) == sizeof(rows));
}
