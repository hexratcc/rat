// expect: 0
// include-dir: .
// output:
//| checksum = 8981AAFA
// Options:   --seed 341 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed341.c
#include "csmith.h"


static long __undefined;



static int32_t g_3 = (-1L);
static int16_t g_5 = 0xAF8BL;
static int64_t g_6 = 0L;
static int8_t g_7[8][10][3] = {{{0x9DL,0xC4L,(-7L)},{0x85L,9L,0x84L},{0x74L,0x9DL,(-7L)},{(-4L),(-1L),0x9CL},{0x94L,(-1L),(-8L)},{0xD5L,(-8L),1L},{0x40L,0x51L,0x94L},{1L,(-2L),0x2CL},{2L,0x3FL,0x19L},{0x84L,0xF6L,0x9DL}},{{(-7L),0xC4L,5L},{(-5L),(-5L),0x4CL},{0L,(-7L),0x35L},{0x7DL,1L,0x23L},{0x94L,0x0AL,0x9DL},{0xE6L,0L,9L},{0x3AL,0x2EL,0x3AL},{0xF6L,0x85L,0x34L},{0x03L,(-7L),0xC0L},{0x2CL,(-1L),0xA3L}},{{(-8L),0xE7L,(-3L)},{0x2CL,(-1L),0xF0L},{0x03L,0x39L,0L},{0xF6L,0x79L,(-1L)},{0x3AL,(-9L),0x94L},{0L,0x63L,(-8L)},{0x65L,0L,0x35L},{9L,1L,0x46L},{(-7L),(-8L),0xC0L},{0xF0L,0x4CL,0L}},{{0x94L,0L,0x51L},{(-1L),0x8CL,1L},{0x53L,0x39L,(-1L)},{9L,0xF6L,0x25L},{0x35L,(-8L),(-8L)},{0xA3L,0x44L,1L},{0x65L,2L,0L},{0xD5L,0x85L,9L},{(-1L),1L,0xC2L},{1L,0x85L,0L}},{{(-9L),2L,1L},{0x2CL,0x44L,(-1L)},{0x7DL,(-8L),(-3L)},{0xE6L,0xF6L,(-1L)},{0L,0x39L,0x94L},{0x84L,0x8CL,1L},{0x3AL,0L,0x57L},{0xD5L,0x4CL,(-8L)},{0x19L,(-8L),0x39L},{(-1L),1L,0xA3L}},{{0x39L,0L,1L},{0xF0L,0x63L,1L},{0x53L,(-9L),0x51L},{0x79L,0x79L,0x84L},{0x57L,0x39L,(-9L)},{(-1L),(-1L),1L},{0x35L,0xE7L,0xBEL},{9L,(-1L),1L},{0x19L,(-7L),(-9L)},{1L,0x85L,0x84L}},{{0xC2L,0x2EL,0x51L},{1L,0L,1L},{0x03L,(-1L),1L},{0xE6L,9L,0xA3L},{0xBEL,(-8L),0x39L},{0x25L,(-1L),(-8L)},{0L,(-9L),0x57L},{0xF6L,(-1L),1L},{(-1L),0x03L,0x94L},{1L,0x4CL,(-1L)}},{{0xC0L,0L,(-3L)},{(-1L),2L,(-1L)},{(-7L),0x40L,1L},{9L,0x23L,0L},{0x57L,(-9L),0xC2L},{(-1L),0x8CL,9L},{0x57L,(-9L),0L},{9L,0x84L,1L},{(-7L),0x7DL,(-8L)},{(-5L),0x9AL,1L}}};
static volatile int32_t g_8 = 0xAE26E165L;
static int32_t g_9[4][5] = {{0x395F87B7L,(-10L),1L,1L,(-10L)},{(-10L),(-1L),0x395F87B7L,(-10L),1L},{0xBEC7A429L,(-10L),9L,(-10L),0xBEC7A429L},{0x395F87B7L,0x507B3925L,(-1L),1L,0x507B3925L}};
static uint32_t g_10 = 0xB460D54BL;



static uint16_t  func_1(void);




static uint16_t  func_1(void)
{ 
    int32_t *l_2 = &g_3;
    int32_t *l_4[7] = {&g_3,&g_3,&g_3,&g_3,&g_3,&g_3,&g_3};
    int i;
    g_10++;
    return g_7[7][0][0];
}





int main (int argc, char* argv[])
{
    int i, j, k;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_3, "g_3", print_hash_value);
    transparent_crc(g_5, "g_5", print_hash_value);
    transparent_crc(g_6, "g_6", print_hash_value);
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 10; j++)
        {
            for (k = 0; k < 3; k++)
            {
                transparent_crc(g_7[i][j][k], "g_7[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    transparent_crc(g_8, "g_8", print_hash_value);
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 5; j++)
        {
            transparent_crc(g_9[i][j], "g_9[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_10, "g_10", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
