// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
char *hello(void) { return "hi"; }
int (*get(void))(int);
int (*get(void))(int) { return inc; }
int (*pick(int which))(int) { return which ? inc : dec; }
char *(*greeter(void))(void) { return hello; }
int (*(*gpg)(void))(int) = get;
int (*(*table[2])(int))(int) = {pick, pick};
int use(int (*(*g)(int))(int)) { return g(0)(10); }
int main(void)
{
    int (*local(void))(int);
    int (*(*pg)(void))(int) = get;
    int (*(*pp)(int))(int) = &pick;
    int (*cb)(int) = get();
    return get()(3) != 4 || pick(1)(5) != 6 || pick(0)(5) != 4 ||
           greeter()()[1] != 'i' || pg()(1) != 2 || gpg()(2) != 3 ||
           pp(0)(9) != 8 || cb(0) != 1 || use(pick) != 9 ||
           local()(7) != 8 || table[1](1)(1) != 2;
}
int (*local(void))(int) { return inc; }
