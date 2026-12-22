#define LITTLEENDIAN 1
#define INLINE inline
// no SOFTFLOAT_INTRINSIC_INT128, rat has no 128-bit integers
#ifdef SOFTFLOAT_FAST_INT64
#define SOFTFLOAT_BUILTIN_CLZ 1
#include "opts-GCC.h"
#endif
