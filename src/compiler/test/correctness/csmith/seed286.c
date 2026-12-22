// expect: 0
// include-dir: .
// output:
//| checksum = A374F530
// Options:   --seed 286 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed286.c
#include "csmith.h"


static long __undefined;



static uint8_t g_7 = 250UL;
static int32_t g_32 = 0x00457023L;
static int64_t g_50 = 3L;
static int64_t g_52 = 0x07CB0BE945D44756LL;
static uint64_t g_54 = 18446744073709551615UL;
static uint64_t g_56 = 18446744073709551608UL;
static int32_t g_58 = 8L;
static int32_t * volatile g_57 = &g_58;
static volatile uint8_t g_66 = 4UL;
static const volatile uint8_t *g_65 = &g_66;
static const volatile uint8_t * volatile *g_64 = &g_65;
static int32_t *g_70 = &g_58;
static int32_t ** volatile g_69 = &g_70;
static int32_t * volatile g_72 = &g_58;
static uint64_t g_81 = 6UL;
static uint8_t *g_83 = &g_7;



static uint8_t  func_1(void);
static const int32_t  func_2(uint32_t  p_3, uint8_t  p_4);
static int32_t * func_10(const uint16_t  p_11, int32_t  p_12, uint8_t * p_13, int32_t * const  p_14);
static const uint16_t  func_19(uint8_t  p_20, uint8_t * p_21, uint8_t * const  p_22, uint8_t * p_23);




static uint8_t  func_1(void)
{ 
    int32_t l_5[8][6] = {{4L,0L,0x83111738L,0x83111738L,0L,4L},{0x3244D513L,(-1L),0x83111738L,4L,(-6L),0x3244D513L},{0x0693009CL,(-1L),4L,0x0693009CL,0L,0x0693009CL},{0x0693009CL,0L,0x0693009CL,4L,(-1L),0x0693009CL},{0x3244D513L,(-6L),4L,0x83111738L,(-1L),0x3244D513L},{4L,0L,0x83111738L,0x83111738L,0L,4L},{0x3244D513L,(-1L),0x83111738L,4L,(-6L),0x3244D513L},{0x0693009CL,(-1L),4L,0x0693009CL,0x3244D513L,0x8D0D3F7BL}};
    uint8_t *l_6 = &g_7;
    uint8_t **l_77[8][1][8] = {{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}},{{&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6,&l_6}}};
    uint32_t l_84 = 0xDF13F3F2L;
    int i, j, k;
    (*g_72) = func_2(l_5[4][2], (--(*l_6)));
    for (g_54 = 0; (g_54 <= 5); g_54 += 1)
    { 
        uint32_t l_73[4];
        uint8_t **l_76 = &l_6;
        int i;
        for (i = 0; i < 4; i++)
            l_73[i] = 0xB3EEF59DL;
        (*g_70) = l_73[0];
        for (g_56 = 1; (g_56 <= 5); g_56 += 1)
        { 
            uint64_t *l_80 = &g_81;
            uint8_t *l_82 = &g_7;
            int i, j;
            (*g_70) ^= (safe_add_func_uint32_t_u_u(l_5[(g_54 + 2)][g_54], 4UL));
            (*g_70) = (((l_77[5][0][3] = l_76) != ((safe_lshift_func_uint64_t_u_s(((*l_80) = l_5[(g_56 + 2)][g_54]), 34)) , &g_65)) , (((*l_76) = &g_7) == (g_83 = l_82)));
            (**g_69) = l_5[4][2];
        }
    }
    return l_84;
}



static const int32_t  func_2(uint32_t  p_3, uint8_t  p_4)
{ 
    int32_t l_24 = 0L;
    uint8_t *l_59[2];
    int32_t l_60[2][1][10];
    int32_t **l_71 = &g_70;
    int i, j, k;
    for (i = 0; i < 2; i++)
        l_59[i] = (void*)0;
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 1; j++)
        {
            for (k = 0; k < 10; k++)
                l_60[i][j][k] = 0x378C3A3BL;
        }
    }
    (*g_69) = func_10(((safe_rshift_func_uint32_t_u_s(p_4, ((safe_mod_func_uint16_t_u_u(((l_60[0][0][5] &= ((func_19(l_24, &p_4, &g_7, &g_7) , &p_4) != &g_7)) , (safe_mod_func_uint64_t_u_u((+(p_3 <= 0x8D2166A3L)), p_4))), 0x794AL)) & p_4))) & g_32), l_24, l_59[0], &l_24);
    (*g_70) |= 0xC4EE8FA1L;
    (*l_71) = (*g_69);
    return (**l_71);
}



static int32_t * func_10(const uint16_t  p_11, int32_t  p_12, uint8_t * p_13, int32_t * const  p_14)
{ 
    const volatile uint8_t * volatile **l_67 = &g_64;
    int32_t *l_68[7] = {&g_32,&g_32,&g_32,&g_32,&g_32,&g_32,&g_32};
    int i;
    (*l_67) = g_64;
    return l_68[2];
}



static const uint16_t  func_19(uint8_t  p_20, uint8_t * p_21, uint8_t * const  p_22, uint8_t * p_23)
{ 
    int32_t *l_31 = &g_32;
    int32_t l_44 = 0xC53D8B3DL;
    int64_t *l_49 = &g_50;
    int64_t *l_51 = &g_52;
    uint64_t *l_53 = &g_54;
    uint64_t *l_55 = &g_56;
    (*g_57) &= (safe_lshift_func_uint32_t_u_s(((&p_20 != (((((safe_div_func_uint32_t_u_u((safe_sub_func_int64_t_s_s(((void*)0 != l_31), ((*l_55) = ((safe_mod_func_int64_t_s_s((safe_sub_func_uint8_t_u_u((((*l_31) > (&g_32 != ((safe_add_func_uint64_t_u_u((((-1L) < (((safe_unary_minus_func_uint32_t_u((safe_div_func_uint32_t_u_u((safe_mul_func_uint16_t_u_u(((l_44 != ((safe_div_func_uint8_t_u_u((safe_div_func_int32_t_s_s(((((*l_53) = (((*l_51) |= ((*l_49) = (((*l_31) , (g_32 , g_7)) == g_7))) == p_20)) <= 5UL) >= g_32), p_20)), 0xCFL)) , (*l_31))) >= (-1L)), (*l_31))), 4294967290UL)))) & g_32) , 1UL)) < p_20), p_20)) , (void*)0))) , g_54), g_7)), 0xA0CA4D24406997B9LL)) < g_7)))), (-10L))) , g_32) >= (*l_31)) , (*l_31)) , &g_7)) & (*l_31)), 1));
    return p_20;
}





int main (int argc, char* argv[])
{
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_7, "g_7", print_hash_value);
    transparent_crc(g_32, "g_32", print_hash_value);
    transparent_crc(g_50, "g_50", print_hash_value);
    transparent_crc(g_52, "g_52", print_hash_value);
    transparent_crc(g_54, "g_54", print_hash_value);
    transparent_crc(g_56, "g_56", print_hash_value);
    transparent_crc(g_58, "g_58", print_hash_value);
    transparent_crc(g_66, "g_66", print_hash_value);
    transparent_crc(g_81, "g_81", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
