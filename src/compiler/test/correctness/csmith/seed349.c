// expect: 0
// include-dir: .
// output:
//| checksum = D195AFC6
// Options:   --seed 349 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed349.c
#include "csmith.h"


static long __undefined;


union U0 {
   uint32_t  f0;
   const int16_t  f1;
   const uint32_t  f2;
   const uint8_t  f3;
};

union U2 {
   const int16_t  f0;
   int16_t  f1;
   volatile int16_t  f2;
};


static uint32_t g_2[6] = {18446744073709551615UL,18446744073709551615UL,18446744073709551615UL,18446744073709551615UL,18446744073709551615UL,18446744073709551615UL};
static int32_t g_4 = (-1L);
static int32_t g_6 = 0x4185A1FAL;
static union U0 g_25 = {0xDE9AB5C2L};
static uint8_t g_32[2][9] = {{1UL,250UL,1UL,1UL,250UL,1UL,1UL,250UL,1UL},{1UL,250UL,1UL,1UL,250UL,1UL,1UL,250UL,1UL}};
static uint16_t g_42[3] = {65530UL,65530UL,65530UL};
static volatile union U2 g_51 = {0L};
static uint32_t g_53 = 4294967289UL;
static int64_t g_68 = 9L;
static int32_t g_69 = 0L;
static int8_t g_70 = 0x04L;
static volatile int32_t g_71[4] = {0x5ED53545L,0x5ED53545L,0x5ED53545L,0x5ED53545L};



static const int8_t  func_1(void);
static int32_t  func_15(int32_t * p_16, int32_t * p_17, int32_t * p_18, const uint32_t  p_19, int32_t * p_20);
static int32_t * func_21(uint16_t  p_22, int32_t * p_23, union U0  p_24);
static uint64_t  func_36(int32_t * p_37, int32_t * p_38, int16_t  p_39);




static const int8_t  func_1(void)
{ 
    int32_t *l_3 = &g_4;
    int32_t *l_5 = &g_6;
    int32_t *l_35 = &g_6;
    uint32_t *l_52 = &g_25.f0;
    int32_t *l_54 = &g_6;
    int32_t *l_55 = &g_4;
    int32_t *l_56 = &g_4;
    int32_t *l_57 = &g_4;
    int32_t *l_58 = &g_4;
    int32_t *l_59 = &g_4;
    int32_t *l_60 = &g_4;
    int32_t l_61 = (-1L);
    int32_t *l_62 = &g_6;
    int32_t *l_63 = (void*)0;
    int32_t l_64 = (-9L);
    int32_t *l_65 = (void*)0;
    int32_t l_66 = 0xB2C22B60L;
    int32_t *l_67[1];
    int32_t l_72 = 0x59D77607L;
    uint16_t l_73 = 1UL;
    int i;
    for (i = 0; i < 1; i++)
        l_67[i] = &l_64;
    (*l_5) = ((*l_3) ^= g_2[5]);
    g_53 ^= ((safe_lshift_func_int16_t_s_s(((safe_lshift_func_uint32_t_u_s(((*l_52) = ((safe_div_func_int16_t_s_s((((safe_rshift_func_int16_t_s_s((func_15(l_5, &g_6, &g_6, (*l_3), (l_35 = func_21(g_6, &g_6, g_25))) <= 1UL), 14)) , g_51) , (*l_35)), 0x628AL)) < g_2[5])), 8)) == 0xC25CCEB8L), g_2[5])) && (*l_5));
    l_73--;
    return (*l_35);
}



static int32_t  func_15(int32_t * p_16, int32_t * p_17, int32_t * p_18, const uint32_t  p_19, int32_t * p_20)
{ 
    uint64_t *l_40 = (void*)0;
    uint64_t *l_41 = (void*)0;
    uint8_t *l_45 = (void*)0;
    uint8_t *l_46 = &g_32[0][2];
    int32_t l_49[4][4] = {{0L,0L,(-1L),0L},{0L,0xE37D660FL,0xE37D660FL,0L},{0xE37D660FL,0L,0xE37D660FL,0xE37D660FL},{0L,0L,(-1L),0xE37D660FL}};
    int i, j;
    (*p_20) = (func_36(&g_4, &g_4, (((g_2[5] & (p_19 >= (g_2[5] > ((*l_46) = ((++g_42[2]) & g_2[5]))))) , g_2[5]) | (safe_mul_func_uint16_t_u_u(((-1L) >= (((l_49[1][0] & l_49[1][0]) | g_2[4]) , p_19)), l_49[1][0])))) , (*p_16));
    return (*p_20);
}



static int32_t * func_21(uint16_t  p_22, int32_t * p_23, union U0  p_24)
{ 
    int32_t *l_28 = (void*)0;
    int32_t *l_29 = &g_6;
    int32_t *l_30 = &g_6;
    int32_t *l_31 = (void*)0;
    for (p_22 = 5; (p_22 >= 60); p_22 = safe_add_func_int8_t_s_s(p_22, 1))
    { 
        return &g_6;
    }
    ++g_32[0][2];
    return &g_4;
}



static uint64_t  func_36(int32_t * p_37, int32_t * p_38, int16_t  p_39)
{ 
    uint8_t l_50 = 0xB4L;
    return l_50;
}





int main (int argc, char* argv[])
{
    int i, j;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    for (i = 0; i < 6; i++)
    {
        transparent_crc(g_2[i], "g_2[i]", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_4, "g_4", print_hash_value);
    transparent_crc(g_6, "g_6", print_hash_value);
    transparent_crc(g_25.f0, "g_25.f0", print_hash_value);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 9; j++)
        {
            transparent_crc(g_32[i][j], "g_32[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    for (i = 0; i < 3; i++)
    {
        transparent_crc(g_42[i], "g_42[i]", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_51.f0, "g_51.f0", print_hash_value);
    transparent_crc(g_53, "g_53", print_hash_value);
    transparent_crc(g_68, "g_68", print_hash_value);
    transparent_crc(g_69, "g_69", print_hash_value);
    transparent_crc(g_70, "g_70", print_hash_value);
    for (i = 0; i < 4; i++)
    {
        transparent_crc(g_71[i], "g_71[i]", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
