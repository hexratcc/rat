// expect: 0
typedef int (*callback_t)(void);
struct ops { callback_t cb; int (*d)(int); };
int (*f)(void) = (int (*)(void)) 1;
callback_t c = (callback_t) 4;
int (*z)(void) = (int (*)(void)) 0;
struct ops o = { (callback_t) 1, (int (*)(int)) 8 };
struct ops arr[2] = { { (callback_t) 3 }, [1].cb = (callback_t) 4 };
int (*t[2])(void) = { (int (*)(void)) 2, (callback_t) 0 };
int main(void)
{
    static int (*sf)(void) = (int (*)(void)) 3;
    static int (*st[1])(void) = { (int (*)(void)) 5 };
    static struct ops so = { (callback_t) 6 };
    if (f != (callback_t) 1 || c != (callback_t) 4 || z != 0) return 1;
    if (o.cb != (callback_t) 1 || o.d != (int (*)(int)) 8) return 2;
    if (arr[0].cb != (callback_t) 3 || arr[1].cb != (callback_t) 4) return 3;
    if (t[0] != (callback_t) 2 || t[1] != 0) return 4;
    if (sf != (callback_t) 3 || st[0] != (callback_t) 5 || so.cb != (callback_t) 6)
        return 5;
    return 0;
}
