// expect: 0
typedef int count_t(int, ...);
typedef char *name_t(void);
int count(int n, ...) { return n; }
char *name(void) { return "abc"; }
count_t *global_count = count;
name_t *global_name = name;
count_t count2;
name_t name2;
int call_count(count_t *f) { return f(2, 5, 6); }
int main(void) {
    typedef int local_count_t(int, ...);
    typedef char *local_name_t(void);
    local_count_t *lc = count;
    local_name_t *ln = name2;
    name_t *nn = name;
    return lc(3, 1, 2, 3) != 3 || ln()[0] != 'x' || global_count(1, 4) != 1 ||
           global_name()[2] != 'c' || count2(7) != 7 || name2()[1] != 'y' ||
           call_count(count) != 2 || nn()[1] != 'b' ||
           sizeof(name_t *) != sizeof(void *);
}
int count2(int n, ...) { return n; }
char *name2(void) { return "xyz"; }
