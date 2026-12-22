// expect: 0
// include-dir: .
// output:
//| checksum = E9649FB4
// Options:   --seed 39 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed39.c
#include "csmith.h"


static long __undefined;


struct S0 {
   volatile uint8_t  f0;
   int8_t  f1;
   uint32_t  f2;
   const volatile uint64_t  f3;
   volatile unsigned f4 : 24;
   uint32_t  f5;
   int32_t  f6;
};

struct S1 {
   struct S0  f0;
   uint32_t  f1;
   signed f2 : 6;
   uint16_t  f3;
   volatile int32_t  f4;
   volatile uint16_t  f5;
   const uint32_t  f6;
   uint64_t  f7;
   int8_t  f8;
};


static int64_t g_10 = 0xE5411AA84CBED562LL;
static int32_t * volatile g_13 = (void*)0;
static int32_t g_15 = 0xD2A7E9F2L;
static int32_t * const  volatile g_14 = &g_15;
static struct S1 g_16 = {{255UL,1L,0UL,0xAA2910A83AFD4703LL,2960,0xC3532716L,0x9956A218L},0x0ED69376L,5,1UL,0xA2C7A2E4L,6UL,1UL,18446744073709551615UL,-9L};



static struct S1  func_1(void);




static struct S1  func_1(void)
{ 
    uint32_t l_12[9] = {0x2CA335C2L,0x2CA335C2L,0x2CA335C2L,0x2CA335C2L,0x2CA335C2L,0x2CA335C2L,0x2CA335C2L,0x2CA335C2L,0x2CA335C2L};
    int i;
    (*g_14) = (safe_div_func_uint64_t_u_u((safe_lshift_func_int8_t_s_s(0x35L, 3)), (safe_div_func_uint8_t_u_u((safe_lshift_func_uint32_t_u_s(g_10, (~l_12[2]))), g_10))));
    return g_16;
}





int main (int argc, char* argv[])
{
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_10, "g_10", print_hash_value);
    transparent_crc(g_15, "g_15", print_hash_value);
    transparent_crc(g_16.f0.f0, "g_16.f0.f0", print_hash_value);
    transparent_crc(g_16.f0.f1, "g_16.f0.f1", print_hash_value);
    transparent_crc(g_16.f0.f2, "g_16.f0.f2", print_hash_value);
    transparent_crc(g_16.f0.f3, "g_16.f0.f3", print_hash_value);
    transparent_crc(g_16.f0.f4, "g_16.f0.f4", print_hash_value);
    transparent_crc(g_16.f0.f5, "g_16.f0.f5", print_hash_value);
    transparent_crc(g_16.f0.f6, "g_16.f0.f6", print_hash_value);
    transparent_crc(g_16.f1, "g_16.f1", print_hash_value);
    transparent_crc(g_16.f2, "g_16.f2", print_hash_value);
    transparent_crc(g_16.f3, "g_16.f3", print_hash_value);
    transparent_crc(g_16.f4, "g_16.f4", print_hash_value);
    transparent_crc(g_16.f5, "g_16.f5", print_hash_value);
    transparent_crc(g_16.f6, "g_16.f6", print_hash_value);
    transparent_crc(g_16.f7, "g_16.f7", print_hash_value);
    transparent_crc(g_16.f8, "g_16.f8", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
