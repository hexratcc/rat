#ifndef _RATCC_FENV_H
#define _RATCC_FENV_H

#if defined(_WIN32)
#error "<fenv.h> is not available when targeting windows"
#endif

/* glibc values */
#define FE_INVALID 0x01
#define FE_DIVBYZERO 0x04
#define FE_OVERFLOW 0x08
#define FE_UNDERFLOW 0x10
#define FE_INEXACT 0x20
#define FE_ALL_EXCEPT (FE_INEXACT | FE_DIVBYZERO | FE_UNDERFLOW | FE_OVERFLOW | FE_INVALID)

#define FE_TONEAREST 0
#define FE_DOWNWARD 0x400
#define FE_UPWARD 0x800
#define FE_TOWARDZERO 0xc00

typedef unsigned short fexcept_t;

/* glibc layout */
typedef struct {
	unsigned int __rat_x87[7];
	unsigned int __mxcsr;
} fenv_t;

#define FE_DFL_ENV ((const fenv_t*)-1)

int feclearexcept(int excepts);
int fegetexceptflag(fexcept_t* flags, int excepts);
int feraiseexcept(int excepts);
int fesetexceptflag(const fexcept_t* flags, int excepts);
int fetestexcept(int excepts);
int fegetround(void);
int fesetround(int round);
int fegetenv(fenv_t* env);
int feholdexcept(fenv_t* env);
int fesetenv(const fenv_t* env);
int feupdateenv(const fenv_t* env);

#endif
