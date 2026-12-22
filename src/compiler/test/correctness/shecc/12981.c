// expect: 0
typedef int T;
int twice(int x) { return 2 * x; }
int seven(void) { return 7; }
int x9(T v) { return v + 9; }
char *name(void) { return "ab"; }
int apply(int fn(int), int v) { return fn(v); }
int apply2(int (fn)(int), int (v)) { return fn(v); }
int call0(int thunk(void)) { return thunk(); }
int k(int (T));
int k(int f(T)) { return f(1); }
int k2(int (void), int *(int));
int k2(int f(void), int *g(int)) { return f(); }
int strcall(char *s(void)) { return s()[1]; }
int main(void)
{
    return apply(twice, 3) + apply2(twice, 4) + call0(seven) + k(x9) +
           k2(seven, 0) + strcall(name) != 6 + 8 + 7 + 10 + 7 + 'b';
}
