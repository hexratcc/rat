// expect: 0
// include-dir: .
// output:
//| checksum = 8C792238
// Options:   --seed 257 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed257.c
#include "csmith.h"


static long __undefined;



static int32_t g_4 = 0x51D69F42L;
static volatile int64_t g_9 = 0x066C93EE327439CBLL;
static int16_t g_12[6][10][1] = {{{(-3L)},{0xFC1DL},{0L},{0x9589L},{0xFC1DL},{(-3L)},{0L},{0L},{0L},{0L}},{{(-3L)},{0xFC1DL},{0x9589L},{0L},{0xFC1DL},{(-3L)},{0xFC1DL},{0L},{0x9589L},{0xFC1DL}},{{(-3L)},{0L},{0L},{0L},{0L},{(-3L)},{0xFC1DL},{0x9589L},{0L},{0xFC1DL}},{{(-3L)},{0xFC1DL},{0L},{0x9589L},{0xFC1DL},{(-3L)},{0L},{0L},{0L},{0L}},{{(-3L)},{0xFC1DL},{0x9589L},{0L},{0xFC1DL},{(-3L)},{(-3L)},{0x00CDL},{0x1FC2L},{(-3L)}},{{0x9589L},{0x7BC9L},{0x00CDL},{0x00CDL},{0x7BC9L},{0x9589L},{(-3L)},{0x1FC2L},{0x00CDL},{(-3L)}}};
static volatile int64_t g_13 = 0xAA8E55A44198D72ALL;
static int32_t g_14 = 1L;
static volatile uint16_t g_15 = 6UL;



static uint16_t  func_1(void);




static uint16_t  func_1(void)
{ 
    int32_t l_2 = 0x53D06CE1L;
    int32_t *l_3 = &g_4;
    int32_t l_5[8] = {(-5L),(-5L),(-5L),(-5L),(-5L),(-5L),(-5L),(-5L)};
    int32_t *l_6 = (void*)0;
    int32_t *l_7 = &l_5[2];
    int32_t *l_8 = &l_5[2];
    int32_t *l_10 = &g_4;
    int32_t *l_11[8] = {&g_4,&g_4,&g_4,&g_4,&g_4,&g_4,&g_4,&g_4};
    int i;
    g_15++;
    return g_9;
}





int main (int argc, char* argv[])
{
    int i, j, k;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_4, "g_4", print_hash_value);
    transparent_crc(g_9, "g_9", print_hash_value);
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 10; j++)
        {
            for (k = 0; k < 1; k++)
            {
                transparent_crc(g_12[i][j][k], "g_12[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    transparent_crc(g_13, "g_13", print_hash_value);
    transparent_crc(g_14, "g_14", print_hash_value);
    transparent_crc(g_15, "g_15", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
