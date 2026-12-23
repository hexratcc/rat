// expect: 0
int zero(void) { return 0; }
int one(int x) { return x; }
char *name(void) { return "a"; }
int count(int n, ...) { return n; }
typedef int unary_t(int);
typedef int (*unary_ptr)(int);
typedef void (*handler_t)(int);
int unprototyped();
int unprototyped(int x) { return x; }
int old_style() { return 3; }
int apply(int (*fn)(int), int v) { return fn(v); }
int apply_typedef(unary_t *fn, int v) { return fn(v); }
void handler(int s) {}
handler_t install(handler_t f) { return f; }
int (*global_fp)(int) = one;
unary_ptr global_addr = &one;
unary_t *global_null = 0;
int (*global_void_null)(int) = (void *) 0;
struct ops { int (*f)(int); handler_t g; } table = {one, handler};
unary_ptr get(void) { return one; }
int main(void) {
    int (*fp)(int) = one;
    int (*np)(int) = (void *) 0;
    int (*up)() = one;
    int (*up_void)() = zero;
    int (*from_unprototyped)(int) = unprototyped;
    unary_ptr u = fp;
    unary_t *deref = *one;
    struct ops local = {one, handler};
    handler_t old = install(handler);
    old = install(0);
    local.f = u;
    fp = 0;
    fp = up;
    fp = global_fp;
    fp = get();
    np = deref;
    up = old_style;
    return apply(one, 1) + apply_typedef(fp, 1) + apply(u, 1) +
           apply(0 ? one : fp, 1) + local.f(1) + get()(1) + global_addr(1) +
           from_unprototyped(1) + up(0) + table.f(1) + (np == 0) +
           (global_null != 0) + (global_void_null != 0) + (old != 0) !=
           12;
}
