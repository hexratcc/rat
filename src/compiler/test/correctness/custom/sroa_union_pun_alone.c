// expect: 0
// passes: sroa verify
// the bitcasts stay without fold, so each one is lowered
#include "sroa_union_pun.c"
