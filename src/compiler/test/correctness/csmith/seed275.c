// expect: 0
// include-dir: .
// output:
//| checksum = CED72872
// Options:   --seed 275 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed275.c
#include "csmith.h"


static long __undefined;


struct S1 {
   const volatile signed f0 : 28;
   unsigned f1 : 19;
   signed f2 : 6;
   volatile unsigned f3 : 24;
};


static int64_t g_2[1][7] = {{0x946507E673292C5ELL,0x946507E673292C5ELL,0x946507E673292C5ELL,0x946507E673292C5ELL,0x946507E673292C5ELL,0x946507E673292C5ELL,0x946507E673292C5ELL}};
static volatile int32_t g_3 = (-8L);
static volatile int32_t g_4 = 0x15AA9614L;
static volatile int32_t g_5 = (-1L);
static int32_t g_6 = 0xB01D91E6L;
static struct S1 g_7 = {-6271,199,1,488};
static int32_t g_17 = 1L;
static int32_t *g_16 = &g_17;



static struct S1  func_1(void);




static struct S1  func_1(void)
{ 
    int64_t l_8 = 0x8F1E0C863CC1DAB9LL;
    int32_t *l_9 = &g_6;
    int32_t *l_10 = (void*)0;
    int32_t l_11 = 0x5E2DE4BFL;
    int32_t *l_14 = &g_6;
    for (g_6 = 0; (g_6 <= 0); g_6 += 1)
    { 
        return g_7;
    }
    l_11 = ((*l_9) = l_8);
    for (g_6 = 0; (g_6 < (-5)); g_6--)
    { 
        int32_t **l_15 = (void*)0;
        g_16 = l_14;
    }
    return g_7;
}





int main (int argc, char* argv[])
{
    int i, j;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    for (i = 0; i < 1; i++)
    {
        for (j = 0; j < 7; j++)
        {
            transparent_crc(g_2[i][j], "g_2[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_3, "g_3", print_hash_value);
    transparent_crc(g_4, "g_4", print_hash_value);
    transparent_crc(g_5, "g_5", print_hash_value);
    transparent_crc(g_6, "g_6", print_hash_value);
    transparent_crc(g_7.f0, "g_7.f0", print_hash_value);
    transparent_crc(g_7.f1, "g_7.f1", print_hash_value);
    transparent_crc(g_7.f2, "g_7.f2", print_hash_value);
    transparent_crc(g_7.f3, "g_7.f3", print_hash_value);
    transparent_crc(g_17, "g_17", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
