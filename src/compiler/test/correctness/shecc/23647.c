// expect: 7
#ifndef __STDC__
#if 1
#ifdef __STDC__
#else
#ifndef UNKNOWN
#endif
#endif
#elif 0
#endif
#define RESULT 0
#else
#define RESULT 7
#endif
int main(void) { return RESULT; }
