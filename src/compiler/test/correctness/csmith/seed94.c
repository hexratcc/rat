// expect: 0
// include-dir: .
// output:
//| checksum = D54B273B
// Options:   --seed 94 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed94.c
#include "csmith.h"


static long __undefined;



static volatile int32_t g_2 = 1L;
static int32_t g_3[7] = {(-1L),0x8C443EB6L,(-1L),(-1L),0x8C443EB6L,(-1L),(-1L)};
static int32_t g_7 = 0x7563FFAFL;
static int16_t g_14[10] = {(-1L),(-1L),(-1L),(-1L),(-1L),(-1L),(-1L),(-1L),(-1L),(-1L)};
static volatile int8_t g_24 = 8L;
static volatile int8_t g_25[5][9] = {{0L,0x48L,0x22L,0L,0x22L,0x48L,0L,0x48L,0x22L},{4L,1L,1L,4L,1L,1L,4L,1L,1L},{0L,0x48L,0x22L,0L,0x22L,0x48L,0L,0x48L,0x22L},{4L,1L,0x14L,1L,0x14L,0x14L,1L,0x14L,0x14L},{0x22L,(-1L),1L,0x48L,1L,(-1L),0x22L,(-1L),1L}};
static uint32_t g_26 = 4294967295UL;



static int32_t  func_1(void);




static int32_t  func_1(void)
{ 
    int8_t l_10 = 0xBBL;
    int32_t l_13 = 0L;
    uint8_t l_15 = 0UL;
    for (g_3[0] = 0; (g_3[0] > 10); g_3[0] = safe_add_func_int64_t_s_s(g_3[0], 5))
    { 
        int32_t *l_6 = &g_7;
        int32_t *l_8 = &g_7;
        int32_t *l_9 = &g_7;
        int32_t *l_11 = &g_7;
        int32_t *l_12[8][7] = {{&g_3[0],(void*)0,&g_7,(void*)0,&g_3[0],&g_3[0],&g_3[0]},{&g_7,&g_3[0],&g_3[0],&g_3[0],&g_7,&g_7,(void*)0},{&g_3[0],(void*)0,&g_7,(void*)0,&g_3[0],&g_3[0],&g_3[0]},{&g_7,&g_3[0],&g_3[0],&g_3[0],&g_7,&g_7,(void*)0},{&g_3[0],(void*)0,&g_7,(void*)0,&g_3[0],&g_3[0],&g_3[0]},{&g_7,&g_3[0],&g_3[0],&g_3[0],&g_7,&g_7,(void*)0},{&g_3[0],(void*)0,&g_7,(void*)0,&g_3[0],&g_3[0],&g_3[0]},{&g_7,&g_3[0],&g_3[0],&g_3[0],&g_7,&g_7,(void*)0}};
        int i, j;
        ++l_15;
        for (l_10 = 9; (l_10 >= 0); l_10 -= 1)
        { 
            int32_t **l_18 = &l_12[1][1];
            int32_t l_23 = (-3L);
            int i;
            (*l_18) = (void*)0;
            if (g_14[l_10])
                continue;
            for (l_15 = 0; (l_15 <= 37); ++l_15)
            { 
                return (*l_6);
            }
            for (l_13 = 10; (l_13 > (-9)); --l_13)
            { 
                g_26--;
            }
        }
    }
    return g_14[9];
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
    for (i = 0; i < 7; i++)
    {
        transparent_crc(g_3[i], "g_3[i]", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_7, "g_7", print_hash_value);
    for (i = 0; i < 10; i++)
    {
        transparent_crc(g_14[i], "g_14[i]", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_24, "g_24", print_hash_value);
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 9; j++)
        {
            transparent_crc(g_25[i][j], "g_25[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_26, "g_26", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
