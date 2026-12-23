// expect: 0
typedef int (*callback_t)(void);
int (*f)(void) = (int (*)(void)) 1;
callback_t c = (callback_t) 4, n = 0;
int main(void) { return f != (callback_t) 1 || c != (callback_t) 4 || n; }
