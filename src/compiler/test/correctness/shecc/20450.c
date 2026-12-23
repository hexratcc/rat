// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*get_t(void))(int);
typedef int (*pick_t(int which))(int);
get_t get;
pick_t pick;
int (*const cget(void))(int);
get_t *pointer_to_get = get;
int main(void)
{
    typedef int (*local_t(void))(int);
    local_t *local = get;
    return get()(1) != 2 || pick(0)(5) != 4 || cget()(2) != 3 ||
           pointer_to_get()(3) != 4 || local()(4) != 5;
}
int (*get(void))(int) { return inc; }
int (*pick(int which))(int) { return which ? inc : dec; }
int (*const cget(void))(int) { return inc; }
