#include <time.h>
#include "tommath.h"

/* called behind a false MP_HAS(), rat -O0 keeps the calls */
mp_err s_read_arc4random(void *p, size_t n) { return MP_ERR; }
mp_err s_read_wincsp(void *p, size_t n) { return MP_ERR; }
mp_err s_read_getrandom(void *p, size_t n) { return MP_ERR; }
mp_err s_read_ltm_rng(void *p, size_t n) { return MP_ERR; }
void does_not_exist(void) {}

/* the fixed seed of demo/test.c */
time_t ltm_fixed_time(time_t *t) { return 23; }
