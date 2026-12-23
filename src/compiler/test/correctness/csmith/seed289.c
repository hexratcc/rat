// expect: 0
// include-dir: .
// output:
//| checksum = 2491F7E0
// Options:   --seed 289 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed289.c
#include "csmith.h"


static long __undefined;


struct S1 {
   int32_t  f0;
   uint8_t  f1;
};


static volatile int32_t g_2 = 0x137B1891L;
static int32_t g_3 = 0L;
static int32_t g_7[9][9] = {{(-1L),0x92E3F915L,(-2L),0x3EE32743L,0L,0x5405732AL,0L,0x3EE32743L,(-2L)},{0x92E3F915L,0x92E3F915L,0x1C03809DL,0x98D72A67L,0x4CAA8E55L,(-1L),0xBC999589L,0x5405732AL,0x0FDB6968L},{0L,(-1L),0L,0xD3335637L,(-1L),0x7110E6B6L,0x1D2250DBL,0x8B4DFECBL,0xFAEB382EL},{(-2L),0x1D2250DBL,0x1C03809DL,0x39F5FA31L,2L,1L,0x0168AA2DL,1L,2L},{0x39F5FA31L,(-2L),(-2L),0x39F5FA31L,0x10789328L,0L,0x5405732AL,(-1L),0x98D72A67L},{(-1L),2L,0x10789328L,0x61FC2DA8L,(-1L),(-1L),0xFAEB382EL,1L,0x5613717BL},{0x1C03809DL,0xD3335637L,(-6L),0x0FDB6968L,(-1L),0x0168AA2DL,0x4CAA8E55L,0x1D2250DBL,0x4CAA8E55L},{0x0168AA2DL,0x1D2250DBL,(-1L),(-1L),0x1D2250DBL,0x0168AA2DL,0x7110E6B6L,0x92E3F915L,0x61FC2DA8L},{(-2L),0x0FDB6968L,0L,0L,(-1L),(-1L),0x39F5FA31L,0x4CAA8E55L,0x1C03809DL}};
static struct S1 g_15 = {0x55A24B83L,254UL};
static struct S1 * volatile g_16 = (void*)0;
static struct S1 * volatile g_17 = &g_15;



static int16_t  func_1(void);




static int16_t  func_1(void)
{ 
    int64_t l_8 = 0x7B47E0FA1A8F1EDDLL;
    int32_t l_9 = 9L;
    for (g_3 = 0; (g_3 != (-16)); g_3 = safe_sub_func_uint16_t_u_u(g_3, 8))
    { 
        int32_t *l_6[3];
        uint32_t l_10 = 1UL;
        int i;
        for (i = 0; i < 3; i++)
            l_6[i] = &g_7[4][1];
        if (g_3)
            break;
        --l_10;
        for (l_10 = 0; (l_10 >= 7); ++l_10)
        { 
            (*g_17) = g_15;
        }
    }
    return g_7[3][5];
}





int main (int argc, char* argv[])
{
    int i, j;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_2, "g_2", print_hash_value);
    transparent_crc(g_3, "g_3", print_hash_value);
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            transparent_crc(g_7[i][j], "g_7[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_15.f0, "g_15.f0", print_hash_value);
    transparent_crc(g_15.f1, "g_15.f1", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
