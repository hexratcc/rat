// expect: 0
// include-dir: .
// output:
//| checksum = 34F492DC
// Options:   --seed 47 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed47.c
#include "csmith.h"


static long __undefined;



static int32_t g_2[4][4][9] = {{{(-6L),(-1L),(-6L),(-6L),(-1L),(-6L),(-6L),(-1L),(-6L)},{(-6L),(-1L),(-6L),(-6L),(-1L),(-6L),(-6L),(-1L),(-6L)},{(-6L),(-1L),(-6L),(-6L),(-1L),(-6L),(-6L),(-1L),(-6L)},{(-6L),(-1L),(-6L),(-6L),(-1L),(-6L),(-6L),(-1L),(-6L)}},{{(-6L),(-1L),(-6L),(-6L),(-1L),(-6L),(-6L),(-1L),(-6L)},{(-6L),(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL}},{{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL}},{{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL},{0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL,0x2C7C8A6BL,(-6L),0x2C7C8A6BL}}};



static uint32_t  func_1(void);




static uint32_t  func_1(void)
{ 
    for (g_2[3][2][7] = 29; (g_2[3][2][7] <= (-4)); --g_2[3][2][7])
    { 
        int32_t *l_6 = &g_2[1][1][1];
        int32_t **l_5 = &l_6;
        (*l_5) = &g_2[3][2][7];
    }
    return g_2[3][2][7];
}





int main (int argc, char* argv[])
{
    int i, j, k;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            for (k = 0; k < 9; k++)
            {
                transparent_crc(g_2[i][j][k], "g_2[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
