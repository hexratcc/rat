// expect: 21
#if 1
#define A 1
#if 0
#if 1
#if 1
#endif
#else
#endif
#define A 99
#elif 1
#ifdef UNKNOWN
#if 1
#endif
#elif 1
#define B 4
#endif
#else
#define B 99
#endif
#ifndef __STDC__
#if 0
#endif
#else
#define C 16
#endif
#endif
int main(void) { return A + B + C; }
