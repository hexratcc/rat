// a shared library defines atexit, libc_nonshared.a must not replace it
int atexit(void (*handler)(void));
int main(void) { return atexit(0); }
