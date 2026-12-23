// expect: 0
// include-dir: .
// output:
//| checksum = D312D87F
// Options:   --seed 68 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed68.c
#include "csmith.h"


static long __undefined;


struct S0 {
   signed f0 : 16;
};

struct S1 {
   signed f0 : 8;
   volatile signed f1 : 12;
   volatile struct S0  f2;
   int8_t  f3;
   volatile unsigned f4 : 16;
   signed f5 : 6;
   volatile unsigned f6 : 12;
};

union U3 {
   const int64_t  f0;
};

union U4 {
   uint32_t  f0;
   uint16_t  f1;
   int32_t  f2;
   const uint32_t  f3;
};

union U5 {
   int32_t  f0;
};


static union U4 g_13 = {4294967295UL};
static const union U5 g_14 = {0x78213AF7L};
static union U5 g_16[9] = {{0x5D367296L},{0x5D367296L},{0x5D367296L},{0x5D367296L},{0x5D367296L},{0x5D367296L},{0x5D367296L},{0x5D367296L},{0x5D367296L}};
static struct S0 g_18 = {-169};
static int32_t * volatile g_23 = &g_13.f2;
static int32_t * volatile g_24 = &g_13.f2;
static int32_t g_26 = (-3L);
static struct S1 g_28[6][3][2] = {{{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}}},{{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}}},{{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}}},{{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}}},{{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}}},{{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}},{{-15,0,{4},1L,87,-2,10},{-15,0,{4},1L,87,-2,10}}}};
static struct S1 *g_30 = &g_28[3][1][1];
static struct S1 ** volatile g_29[10] = {&g_30,&g_30,&g_30,&g_30,&g_30,&g_30,&g_30,&g_30,&g_30,&g_30};
static uint16_t g_58 = 0x7EF2L;
static uint16_t g_61 = 1UL;
static volatile struct S1 g_64 = {-4,-37,{128},0xFBL,62,-3,21};
static uint8_t g_65 = 0xE8L;
static int32_t g_67 = 0x66DBAC6BL;
static union U3 g_78 = {0xD3B6D3E8DF325EC3LL};
static int64_t g_85 = 0x8CD9319A48A8D7FALL;
static int8_t g_86 = (-4L);
static volatile struct S1 g_90 = {-3,6,{26},-1L,23,-3,2};
static int16_t g_93 = 0L;
static volatile int32_t g_97 = (-6L);
static volatile int32_t * volatile g_96 = &g_97;
static int64_t *g_119 = &g_85;
static int32_t *g_133[4][6][2] = {{{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67},{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67}},{{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67},{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67}},{{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67},{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67}},{{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67},{&g_13.f2,&g_67},{&g_67,&g_67},{&g_13.f2,&g_67}}};
static int32_t ** volatile g_132 = &g_133[3][1][1];
static struct S1 g_134 = {-0,3,{-251},0L,137,-3,41};



static union U4  func_1(void);
static struct S1  func_2(const union U3  p_3, int64_t  p_4);
static const union U3  func_5(uint32_t  p_6);
static uint32_t  func_7(union U4  p_8, const union U5  p_9, uint16_t  p_10, union U5  p_11, struct S0  p_12);




static union U4  func_1(void)
{ 
    union U5 *l_15[7] = {&g_16[6],&g_16[6],&g_16[8],&g_16[6],&g_16[6],&g_16[8],&g_16[6]};
    union U5 *l_17 = &g_16[8];
    union U4 l_104 = {0x0698F759L};
    struct S1 *l_135 = &g_28[3][1][1];
    uint16_t *l_165 = &g_61;
    int8_t *l_166 = &g_86;
    const uint8_t l_167[8][3] = {{1UL,1UL,1UL},{1UL,1UL,1UL},{1UL,1UL,1UL},{1UL,1UL,1UL},{1UL,1UL,1UL},{1UL,1UL,1UL},{1UL,1UL,1UL},{1UL,1UL,1UL}};
    uint8_t l_168 = 0xA3L;
    int32_t *l_169[7] = {&g_67,(void*)0,(void*)0,&g_67,(void*)0,(void*)0,&g_67};
    int16_t l_170[4][10] = {{0xE3D5L,0x1358L,0xE3D5L,0xA79BL,0x8090L,0x8090L,0xA79BL,0xE3D5L,0x1358L,0xE3D5L},{0xE3D5L,(-9L),0x1358L,0L,0x1358L,(-9L),0xE3D5L,0xE3D5L,(-9L),0x1358L},{(-9L),0xE3D5L,0xE3D5L,(-9L),0x1358L,0L,0x1358L,(-9L),0xE3D5L,0xE3D5L},{0x1358L,0xE3D5L,0xA79BL,0x8090L,0x8090L,0xA79BL,0xE3D5L,0x1358L,0xE3D5L,0xA79BL}};
    uint16_t l_171 = 0xF7C0L;
    uint64_t l_172[1];
    int i, j;
    for (i = 0; i < 1; i++)
        l_172[i] = 18446744073709551614UL;
    return l_104;
}



static struct S1  func_2(const union U3  p_3, int64_t  p_4)
{ 
    int64_t *l_110 = (void*)0;
    const union U4 l_111 = {0xE43F028FL};
    int32_t l_114[4][8] = {{0xF3222122L,(-1L),0L,(-1L),0xF3222122L,0xF3222122L,(-1L),0L},{0xF3222122L,0xF3222122L,(-1L),0L,(-1L),0xF3222122L,0xF3222122L,(-1L)},{0x0B70258BL,(-1L),(-1L),0x0B70258BL,0xF04E7F97L,0x0B70258BL,(-1L),(-1L)},{(-1L),0xF04E7F97L,0L,0L,0xF04E7F97L,(-1L),0xF04E7F97L,0L}};
    union U5 l_115 = {0x9B0E5071L};
    struct S0 * const l_116 = &g_18;
    int32_t l_117 = 0x111B8B91L;
    int64_t **l_118[7];
    int32_t *l_120 = &g_67;
    int32_t *l_121 = &g_13.f2;
    int16_t *l_129 = &g_93;
    uint16_t *l_130 = (void*)0;
    uint16_t *l_131 = &g_61;
    int i, j;
    for (i = 0; i < 7; i++)
        l_118[i] = (void*)0;
    (*l_121) = ((*l_120) ^= (safe_div_func_int16_t_s_s((safe_rshift_func_int16_t_s_u(0xE58DL, (+(l_110 != (l_111 , (g_119 = (((safe_mod_func_uint64_t_u_u(((l_114[3][5] ^= ((&g_58 != (void*)0) && l_111.f0)) & (((l_115 , (l_117 |= (((g_14.f0 && p_4) , (void*)0) == l_116))) ^ 0UL) , 0x84L)), l_115.f0)) != l_111.f0) , (void*)0))))))), p_4)));
    (*l_121) = (p_4 <= ((*l_131) |= (safe_sub_func_int32_t_s_s(((*l_120) = 1L), (~(((safe_mul_func_uint16_t_u_u(((*g_23) >= (safe_mul_func_uint64_t_u_u(g_26, ((-6L) > ((*l_129) = p_4))))), (0xDABA5DBC7C0104BDLL && (0xF33DL != ((*l_121) < 0L))))) > p_3.f0) != 0xF87EL))))));
    (*g_132) = &g_67;
    return g_134;
}



static const union U3  func_5(uint32_t  p_6)
{ 
    struct S1 *l_27 = &g_28[3][1][1];
    struct S1 **l_31[4] = {&l_27,&l_27,&l_27,&l_27};
    struct S1 *l_32 = &g_28[2][0][1];
    struct S0 *l_33[3];
    const union U3 l_103 = {0x68E361316C4F008FLL};
    int i;
    for (i = 0; i < 3; i++)
        l_33[i] = (void*)0;
    l_32 = l_27;
    g_28[3][1][1].f2 = (g_18 = g_28[3][1][1].f2);
    for (g_13.f1 = 0; (g_13.f1 <= 8); g_13.f1 += 1)
    { 
        union U4 l_39[3][4] = {{{0x06A54EE8L},{0x06A54EE8L},{0x09C591EBL},{0x06A54EE8L}},{{0x06A54EE8L},{0x786CB52FL},{0x786CB52FL},{0x06A54EE8L}},{{0x786CB52FL},{0x06A54EE8L},{0x786CB52FL},{0x786CB52FL}}};
        struct S1 *l_81[7];
        int i, j;
        for (i = 0; i < 7; i++)
            l_81[i] = (void*)0;
        for (p_6 = 0; (p_6 <= 8); p_6 += 1)
        { 
            uint64_t l_34 = 18446744073709551608UL;
            int8_t l_63 = 1L;
            l_34 |= p_6;
            for (g_26 = 1; (g_26 <= 8); g_26 += 1)
            { 
                uint16_t *l_57 = &g_58;
                uint16_t *l_59 = (void*)0;
                uint16_t *l_60 = &g_61;
                int32_t l_62 = 8L;
                int32_t *l_66 = &g_67;
                (*l_66) &= (safe_div_func_int16_t_s_s(((safe_sub_func_uint32_t_u_u(((l_39[1][2] , l_34) < (((+(1L & (safe_div_func_uint16_t_u_u(((safe_add_func_int8_t_s_s(l_39[1][2].f0, ((safe_lshift_func_uint64_t_u_s((safe_rshift_func_uint16_t_u_s(((-8L) || ((safe_sub_func_int16_t_s_s(((safe_rshift_func_int16_t_s_u(p_6, (safe_div_func_int64_t_s_s(0x46D72D30A9375314LL, p_6)))) | (((safe_lshift_func_uint16_t_u_s(((*l_60) = ((*l_57) = p_6)), 11)) & g_18.f0) != l_62)), p_6)) == g_16[8].f0)), 12)), l_63)) , p_6))) || g_28[3][1][1].f4), l_39[1][2].f0)))) , g_64) , p_6)), g_14.f0)) ^ g_13.f1), g_65));
                (*l_66) = (~(((((*l_66) == (*l_66)) != (((safe_rshift_func_int16_t_s_s((safe_sub_func_uint16_t_u_u((((((-2L) != (((safe_add_func_uint32_t_u_u((~(safe_sub_func_int16_t_s_s((3L | 1L), 8UL))), (((l_63 <= 4294967295UL) , l_33[0]) != (void*)0))) | p_6) , g_28[3][1][1].f2.f0)) | 0xCAL) , g_78) , 0x91D7L), (*l_66))), 8)) & 0x25347F8B30C50D1BLL) ^ 2L)) || 0xC7FA1D57L) | l_63));
                if (l_39[1][2].f0)
                    break;
            }
        }
        for (g_26 = 0; (g_26 <= 1); g_26 += 1)
        { 
            struct S1 *l_82[8][7][4] = {{{&g_28[1][0][1],&g_28[3][1][1],&g_28[2][1][1],(void*)0},{&g_28[3][2][1],&g_28[1][0][1],&g_28[1][1][1],&g_28[3][1][1]},{&g_28[4][1][0],(void*)0,(void*)0,&g_28[4][1][0]},{&g_28[3][1][1],&g_28[0][2][0],(void*)0,&g_28[4][1][0]},{&g_28[3][1][1],&g_28[3][2][1],&g_28[2][2][1],&g_28[2][1][1]},{(void*)0,&g_28[3][1][1],(void*)0,&g_28[2][1][1]},{&g_28[3][1][1],&g_28[3][2][1],(void*)0,&g_28[4][1][0]}},{{&g_28[0][2][0],&g_28[0][2][0],(void*)0,&g_28[4][1][0]},{&g_28[3][2][1],(void*)0,&g_28[0][2][0],&g_28[1][1][1]},{(void*)0,&g_28[3][1][1],&g_28[4][1][0],&g_28[3][0][0]},{&g_28[3][1][1],(void*)0,&g_28[3][1][1],(void*)0},{&g_28[3][2][1],&g_28[4][1][0],&g_28[5][2][1],&g_28[3][1][1]},{&g_28[2][1][1],&g_28[4][2][1],&g_28[3][0][0],&g_28[4][2][1]},{&g_28[3][1][1],(void*)0,&g_28[4][2][1],&g_28[3][1][1]}},{{&g_28[3][1][1],&g_28[4][1][0],&g_28[1][1][1],&g_28[3][2][1]},{(void*)0,&g_28[2][1][0],&g_28[0][2][0],&g_28[3][2][0]},{(void*)0,&g_28[5][0][1],&g_28[1][1][1],&g_28[2][2][1]},{&g_28[3][1][1],&g_28[3][2][0],&g_28[4][2][1],&g_28[1][0][1]},{&g_28[3][1][1],&g_28[1][1][1],&g_28[3][0][0],&g_28[3][1][1]},{&g_28[2][1][1],(void*)0,&g_28[5][2][1],&g_28[5][0][1]},{&g_28[3][2][1],&g_28[5][2][1],&g_28[3][1][1],&g_28[3][1][1]}},{{&g_28[3][1][1],&g_28[3][1][1],&g_28[4][1][0],(void*)0},{(void*)0,&g_28[2][2][1],&g_28[0][2][0],&g_28[0][2][0]},{&g_28[3][2][1],&g_28[3][2][1],(void*)0,&g_28[3][1][1]},{&g_28[0][2][0],(void*)0,(void*)0,&g_28[0][2][0]},{&g_28[3][1][1],&g_28[3][1][1],(void*)0,(void*)0},{(void*)0,&g_28[3][1][1],&g_28[2][2][1],&g_28[0][2][0]},{&g_28[3][1][1],(void*)0,(void*)0,&g_28[3][1][1]}},{{&g_28[3][1][1],&g_28[3][2][1],(void*)0,&g_28[0][2][0]},{&g_28[4][1][0],&g_28[2][2][1],&g_28[4][1][0],(void*)0},{(void*)0,&g_28[3][1][1],&g_28[3][1][1],&g_28[3][1][1]},{&g_28[3][1][1],&g_28[5][2][1],&g_28[3][1][1],&g_28[5][0][1]},{&g_28[3][1][1],(void*)0,&g_28[3][1][1],&g_28[3][1][1]},{&g_28[3][1][1],&g_28[1][1][1],&g_28[3][1][1],&g_28[1][0][1]},{&g_28[4][1][0],&g_28[3][2][0],&g_28[3][2][1],&g_28[2][2][1]}},{{(void*)0,&g_28[5][0][1],&g_28[3][1][1],&g_28[3][2][0]},{(void*)0,&g_28[2][1][0],&g_28[3][1][1],&g_28[3][2][1]},{(void*)0,&g_28[4][1][0],&g_28[3][2][1],&g_28[3][1][1]},{&g_28[4][1][0],(void*)0,&g_28[3][1][1],&g_28[4][2][1]},{&g_28[3][1][1],&g_28[4][2][1],&g_28[3][1][1],&g_28[3][1][1]},{&g_28[3][1][1],&g_28[4][1][0],&g_28[3][1][1],(void*)0},{&g_28[3][1][1],(void*)0,&g_28[3][1][1],&g_28[3][0][0]}},{{(void*)0,&g_28[3][1][1],&g_28[4][1][0],&g_28[1][1][1]},{&g_28[4][1][0],(void*)0,(void*)0,&g_28[4][1][0]},{&g_28[3][1][1],&g_28[0][2][0],(void*)0,&g_28[4][1][0]},{&g_28[3][1][1],&g_28[3][2][1],&g_28[2][2][1],&g_28[2][1][1]},{(void*)0,&g_28[3][1][1],(void*)0,&g_28[2][1][1]},{&g_28[3][1][1],&g_28[3][2][1],(void*)0,&g_28[4][1][0]},{&g_28[0][2][0],&g_28[0][2][0],(void*)0,&g_28[4][1][0]}},{{&g_28[3][2][1],(void*)0,&g_28[2][2][1],&g_28[4][1][0]},{&g_28[3][0][0],&g_28[3][1][1],&g_28[3][1][1],(void*)0},{&g_28[3][2][1],&g_28[3][1][1],(void*)0,&g_28[3][0][0]},{(void*)0,&g_28[1][0][1],&g_28[3][1][1],(void*)0},{&g_28[3][1][1],&g_28[5][0][1],(void*)0,&g_28[5][0][1]},{&g_28[2][1][0],&g_28[3][0][0],&g_28[5][0][1],&g_28[3][1][1]},{&g_28[3][1][1],&g_28[3][1][1],&g_28[4][1][0],(void*)0}}};
            struct S1 *l_83 = &g_28[3][1][1];
            int64_t *l_84[1];
            int32_t l_94[5][5][1] = {{{(-7L)},{1L},{0xFF5D3455L},{0xD6C3E8AFL},{0xFF5D3455L}},{{1L},{(-7L)},{0x607CF515L},{0xF293FBD4L},{0xF293FBD4L}},{{0x607CF515L},{(-7L)},{1L},{0xFF5D3455L},{0xD6C3E8AFL}},{{0xFF5D3455L},{1L},{(-7L)},{0x607CF515L},{0xF293FBD4L}},{{0xF293FBD4L},{0x607CF515L},{(-7L)},{1L},{0xFF5D3455L}}};
            int i, j, k;
            for (i = 0; i < 1; i++)
                l_84[i] = &g_85;
        }
    }
    return l_103;
}



static uint32_t  func_7(union U4  p_8, const union U5  p_9, uint16_t  p_10, union U5  p_11, struct S0  p_12)
{ 
    union U5 *l_19[4] = {&g_16[8],&g_16[8],&g_16[8],&g_16[8]};
    union U5 *l_21[8] = {&g_16[1],&g_16[1],&g_16[1],&g_16[1],&g_16[1],&g_16[1],&g_16[1],&g_16[1]};
    union U5 **l_20 = &l_21[3];
    int32_t *l_22 = &g_13.f2;
    int32_t l_25[4] = {(-5L),(-5L),(-5L),(-5L)};
    int i;
    g_18.f0 |= (l_19[1] == ((*l_20) = l_19[1]));
    return l_25[2];
}





int main (int argc, char* argv[])
{
    int i, j, k;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_13.f0, "g_13.f0", print_hash_value);
    transparent_crc(g_14.f0, "g_14.f0", print_hash_value);
    for (i = 0; i < 9; i++)
    {
        transparent_crc(g_16[i].f0, "g_16[i].f0", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_18.f0, "g_18.f0", print_hash_value);
    transparent_crc(g_26, "g_26", print_hash_value);
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 2; k++)
            {
                transparent_crc(g_28[i][j][k].f0, "g_28[i][j][k].f0", print_hash_value);
                transparent_crc(g_28[i][j][k].f1, "g_28[i][j][k].f1", print_hash_value);
                transparent_crc(g_28[i][j][k].f2.f0, "g_28[i][j][k].f2.f0", print_hash_value);
                transparent_crc(g_28[i][j][k].f3, "g_28[i][j][k].f3", print_hash_value);
                transparent_crc(g_28[i][j][k].f4, "g_28[i][j][k].f4", print_hash_value);
                transparent_crc(g_28[i][j][k].f5, "g_28[i][j][k].f5", print_hash_value);
                transparent_crc(g_28[i][j][k].f6, "g_28[i][j][k].f6", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    transparent_crc(g_58, "g_58", print_hash_value);
    transparent_crc(g_61, "g_61", print_hash_value);
    transparent_crc(g_64.f0, "g_64.f0", print_hash_value);
    transparent_crc(g_64.f1, "g_64.f1", print_hash_value);
    transparent_crc(g_64.f2.f0, "g_64.f2.f0", print_hash_value);
    transparent_crc(g_64.f3, "g_64.f3", print_hash_value);
    transparent_crc(g_64.f4, "g_64.f4", print_hash_value);
    transparent_crc(g_64.f5, "g_64.f5", print_hash_value);
    transparent_crc(g_64.f6, "g_64.f6", print_hash_value);
    transparent_crc(g_65, "g_65", print_hash_value);
    transparent_crc(g_67, "g_67", print_hash_value);
    transparent_crc(g_78.f0, "g_78.f0", print_hash_value);
    transparent_crc(g_85, "g_85", print_hash_value);
    transparent_crc(g_86, "g_86", print_hash_value);
    transparent_crc(g_90.f0, "g_90.f0", print_hash_value);
    transparent_crc(g_90.f1, "g_90.f1", print_hash_value);
    transparent_crc(g_90.f2.f0, "g_90.f2.f0", print_hash_value);
    transparent_crc(g_90.f3, "g_90.f3", print_hash_value);
    transparent_crc(g_90.f4, "g_90.f4", print_hash_value);
    transparent_crc(g_90.f5, "g_90.f5", print_hash_value);
    transparent_crc(g_90.f6, "g_90.f6", print_hash_value);
    transparent_crc(g_93, "g_93", print_hash_value);
    transparent_crc(g_97, "g_97", print_hash_value);
    transparent_crc(g_134.f0, "g_134.f0", print_hash_value);
    transparent_crc(g_134.f1, "g_134.f1", print_hash_value);
    transparent_crc(g_134.f2.f0, "g_134.f2.f0", print_hash_value);
    transparent_crc(g_134.f3, "g_134.f3", print_hash_value);
    transparent_crc(g_134.f4, "g_134.f4", print_hash_value);
    transparent_crc(g_134.f5, "g_134.f5", print_hash_value);
    transparent_crc(g_134.f6, "g_134.f6", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
