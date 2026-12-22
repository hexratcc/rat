// expect: 0
// include-dir: .
// output:
//| checksum = E50AE87A
// Options:   --seed 395 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed395.c
#include "csmith.h"


static long __undefined;


struct S0 {
   const volatile signed f0 : 4;
   volatile signed f1 : 11;
   const signed f2 : 2;
   signed f3 : 5;
   unsigned f4 : 2;
   signed f5 : 19;
   volatile unsigned f6 : 6;
};

union U1 {
   volatile uint16_t  f0;
};

union U2 {
   const volatile int32_t  f0;
   const int32_t  f1;
   volatile int32_t  f2;
   int32_t  f3;
};

union U3 {
   volatile uint32_t  f0;
   uint32_t  f1;
   int64_t  f2;
   uint32_t  f3;
   volatile uint16_t  f4;
};

union U4 {
   const volatile int16_t  f0;
};

union U5 {
   const unsigned f0 : 28;
   uint32_t  f1;
};

union U6 {
   volatile signed f0 : 26;
   uint32_t  f1;
   const uint32_t  f2;
   int64_t  f3;
   const signed f4 : 6;
};

union U7 {
   uint32_t  f0;
   int32_t  f1;
};


static uint32_t g_2 = 4294967289UL;
static uint8_t g_4 = 1UL;
static uint16_t g_33 = 0x00EBL;
static int64_t g_36 = 0xC64E719BA7C3387DLL;
static int64_t g_38 = 0xFADBACD6BCE8D550LL;
static uint32_t g_43[10][8][3] = {{{0UL,0x68A7991AL,0xA6F69A7CL},{0x4C73BE97L,18446744073709551615UL,0UL},{0x267C8CEAL,1UL,0xA6F69A7CL},{0x24E562A0L,0x1AD04870L,0x7CEE57CEL},{0x9E433C58L,0x448071C3L,18446744073709551611UL},{0x61F9DA97L,0UL,0x61F9DA97L},{18446744073709551611UL,0x448071C3L,0x9E433C58L},{0x7CEE57CEL,0x1AD04870L,0x24E562A0L}},{{0xA6F69A7CL,1UL,0x267C8CEAL},{0UL,18446744073709551615UL,0x4C73BE97L},{0xA6F69A7CL,0x68A7991AL,0UL},{0x7CEE57CEL,0xD97811D0L,18446744073709551612UL},{18446744073709551611UL,0xD2634D7FL,3UL},{0x61F9DA97L,18446744073709551610UL,18446744073709551612UL},{0x9E433C58L,18446744073709551608UL,0UL},{0x24E562A0L,0x4C73BE97L,0xE6FCB758L}},{{0xC06FE6C8L,1UL,0xC06FE6C8L},{0xE6FCB758L,0x4C73BE97L,0x92F697C7L},{0x1EE2C157L,0xA6F69A7CL,0x2865603BL},{2UL,1UL,0x82856065L},{0x7C4BD4ACL,0xEBB4DFC4L,0x2A80B09DL},{2UL,0UL,0xD9846C24L},{0x1EE2C157L,3UL,1UL},{0xE6FCB758L,0x6A4789C2L,0x56CF859EL}},{{0xC06FE6C8L,8UL,1UL},{0x92F697C7L,18446744073709551612UL,0xD9846C24L},{0x2865603BL,18446744073709551611UL,0x2A80B09DL},{0x82856065L,0x4E3176A9L,0x82856065L},{0x2A80B09DL,18446744073709551611UL,0x2865603BL},{0xD9846C24L,18446744073709551612UL,0x92F697C7L},{1UL,8UL,0xC06FE6C8L},{0x56CF859EL,0x6A4789C2L,0xE6FCB758L}},{{1UL,3UL,0x1EE2C157L},{0xD9846C24L,0UL,2UL},{0x2A80B09DL,0xEBB4DFC4L,0x7C4BD4ACL},{0x82856065L,1UL,2UL},{0x2865603BL,0xA6F69A7CL,0x1EE2C157L},{0x92F697C7L,0x4C73BE97L,0xE6FCB758L},{0xC06FE6C8L,1UL,0xC06FE6C8L},{0xE6FCB758L,0x4C73BE97L,0x92F697C7L}},{{0x1EE2C157L,0xA6F69A7CL,0x2865603BL},{2UL,1UL,0x82856065L},{0x7C4BD4ACL,0xEBB4DFC4L,0x2A80B09DL},{2UL,0UL,0xD9846C24L},{0x1EE2C157L,3UL,1UL},{0xE6FCB758L,0x6A4789C2L,0x56CF859EL},{0xC06FE6C8L,8UL,1UL},{0x92F697C7L,18446744073709551612UL,0xD9846C24L}},{{0x2865603BL,18446744073709551611UL,0x2A80B09DL},{0x82856065L,0x4E3176A9L,0x82856065L},{0x2A80B09DL,18446744073709551611UL,0x2865603BL},{0xD9846C24L,18446744073709551612UL,0x92F697C7L},{1UL,8UL,0xC06FE6C8L},{0x56CF859EL,0x6A4789C2L,0xE6FCB758L},{1UL,3UL,0x1EE2C157L},{0xD9846C24L,0UL,2UL}},{{0x2A80B09DL,0xEBB4DFC4L,0x7C4BD4ACL},{0x82856065L,1UL,2UL},{0x2865603BL,0xA6F69A7CL,0x1EE2C157L},{0x92F697C7L,0x4C73BE97L,0xE6FCB758L},{0xC06FE6C8L,1UL,0xC06FE6C8L},{0xE6FCB758L,0x4C73BE97L,0x92F697C7L},{0x1EE2C157L,0xA6F69A7CL,0x2865603BL},{2UL,1UL,0x82856065L}},{{0x7C4BD4ACL,0xEBB4DFC4L,0x2A80B09DL},{2UL,0UL,0xD9846C24L},{0x1EE2C157L,3UL,1UL},{0xE6FCB758L,0x6A4789C2L,0x56CF859EL},{0xC06FE6C8L,8UL,1UL},{0x92F697C7L,18446744073709551612UL,0xD9846C24L},{0x2865603BL,18446744073709551611UL,0x2A80B09DL},{0x82856065L,0x4E3176A9L,0x82856065L}},{{0x2A80B09DL,18446744073709551611UL,0x2865603BL},{0xD9846C24L,18446744073709551612UL,0x92F697C7L},{1UL,8UL,0xC06FE6C8L},{0x56CF859EL,0x6A4789C2L,0xE6FCB758L},{1UL,3UL,0x1EE2C157L},{0xD9846C24L,0UL,2UL},{0x2A80B09DL,0xEBB4DFC4L,0x7C4BD4ACL},{0xD97811D0L,0UL,18446744073709551614UL}}};
static uint8_t g_47 = 0UL;
static union U2 g_57 = {-6L};
static volatile union U4 g_59 = {0L};
static volatile union U7 g_60 = {1UL};
static union U3 g_61[4][7] = {{{0x1DE00DC0L},{0x203DA97BL},{0xC681E8B0L},{18446744073709551610UL},{0x92859F96L},{18446744073709551610UL},{0xC681E8B0L}},{{0xFF84D070L},{0xFF84D070L},{18446744073709551615UL},{0UL},{0x203DA97BL},{0xB40DC360L},{0x1DE00DC0L}},{{0x1DE00DC0L},{18446744073709551610UL},{18446744073709551615UL},{18446744073709551615UL},{18446744073709551610UL},{0x1DE00DC0L},{0x92859F96L}},{{0x4F1CC41DL},{18446744073709551615UL},{0xC681E8B0L},{0x92859F96L},{0x203DA97BL},{0x203DA97BL},{0x92859F96L}}};
static int32_t g_67 = (-1L);
static volatile union U6 g_91 = {0x15057498L};
static int16_t g_101 = 0x4869L;
static int16_t *g_103 = &g_101;
static int16_t g_124[7][4][1] = {{{0x5DECL},{0L},{0x5DECL},{0L}},{{0x5DECL},{0L},{0x5DECL},{0L}},{{0x5DECL},{0L},{0x5DECL},{0L}},{{0x5DECL},{0L},{0x5DECL},{0L}},{{0x5DECL},{0L},{0x5DECL},{0L}},{{0x5DECL},{0L},{0x5DECL},{0L}},{{0x5DECL},{0L},{0x5DECL},{0L}}};
static int16_t *g_123 = &g_124[3][2][0];
static union U3 g_155 = {0x4D4B57F4L};
static int64_t *g_157 = &g_155.f2;
static union U5 g_159 = {0x2E483408L};
static int32_t g_164 = 0x42512234L;
static volatile union U1 g_169 = {0xD9F6L};
static uint16_t *g_171[2][6] = {{&g_33,&g_33,&g_33,&g_33,&g_33,&g_33},{&g_33,&g_33,&g_33,&g_33,&g_33,&g_33}};
static uint16_t **g_170 = &g_171[1][1];
static int8_t g_199 = 1L;
static int32_t *g_216[3] = {&g_67,&g_67,&g_67};
static int32_t ** volatile g_215 = &g_216[0];
static const struct S0 g_217 = {1,-27,0,-1,0,-155,3};
static int16_t * const * const g_219 = &g_103;
static int16_t * const * const  volatile * volatile g_218[2] = {&g_219,&g_219};
static union U2 ** volatile g_232 = (void*)0;
static union U2 g_235 = {0L};
static union U2 *g_234 = &g_235;



static const struct S0  func_1(void);
static union U5  func_8(uint64_t  p_9, uint8_t * p_10);
static int32_t  func_15(const uint64_t  p_16, uint8_t * p_17);
static uint64_t  func_18(int8_t  p_19, uint8_t * p_20, int32_t  p_21, int16_t  p_22);




static const struct S0  func_1(void)
{ 
    uint8_t *l_3 = &g_4;
    int32_t l_25[7];
    uint16_t *l_32 = &g_33;
    int64_t *l_34 = (void*)0;
    int64_t *l_35 = &g_36;
    int64_t *l_37[7][6] = {{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38},{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38},{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38},{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38},{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38},{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38},{&g_38,&g_38,&g_38,&g_38,&g_38,&g_38}};
    int32_t l_39 = 0xF5F9BA4AL;
    int16_t *l_40 = (void*)0;
    int16_t *l_41[2];
    int32_t l_42 = 0xF36EAF0AL;
    int32_t *l_163[8] = {(void*)0,(void*)0,(void*)0,(void*)0,(void*)0,(void*)0,(void*)0,(void*)0};
    union U2 *l_231[4][5][4] = {{{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,(void*)0,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57}},{{&g_57,&g_57,(void*)0,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,(void*)0,&g_57},{&g_57,&g_57,&g_57,&g_57}},{{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,(void*)0,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57}},{{&g_57,&g_57,(void*)0,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57},{&g_57,&g_57,&g_57,&g_57}}};
    int i, j, k;
    for (i = 0; i < 7; i++)
        l_25[i] = 0x370CC321L;
    for (i = 0; i < 2; i++)
        l_41[i] = (void*)0;
lbl_213:
    g_164 ^= ((((*l_3) = (g_2 = 4UL)) || ((!((safe_mul_func_int8_t_s_s((&g_4 != (func_8(((safe_rshift_func_int16_t_s_u((safe_sub_func_int32_t_s_s(func_15(func_18((l_25[0] && (l_42 = ((4UL || ((l_39 = (safe_mod_func_int64_t_s_s(((*l_35) |= ((((*l_32) &= (((safe_div_func_int16_t_s_s((l_25[0] >= (safe_add_func_uint8_t_u_u((l_3 != (void*)0), (l_3 == &g_4)))), g_2)) ^ (-1L)) & l_25[0])) <= g_2) >= 0xB6EA4182467468E5LL)), l_25[0]))) | g_38)) >= g_38))), &g_4, l_25[1], g_43[9][5][1]), &g_4), l_25[2])), l_25[1])) , l_25[0]), l_3) , (void*)0)), l_25[5])) | 4L)) > l_25[0])) && 65528UL);
    for (g_33 = 0; (g_33 <= 18); g_33 = safe_add_func_int16_t_s_s(g_33, 2))
    { 
        int8_t l_192 = 2L;
        int16_t * const * const l_222[8] = {&g_123,&l_41[0],&g_123,&l_41[0],&g_123,&l_41[0],&g_123,&l_41[0]};
        int16_t * const * const  volatile * volatile l_221 = &l_222[3];
        uint16_t **l_225 = &g_171[1][1];
        int32_t l_228 = (-1L);
        int i;
        for (g_164 = (-10); (g_164 != (-4)); g_164 = safe_add_func_int64_t_s_s(g_164, 6))
        { 
            uint16_t ***l_172 = &g_170;
            (*l_172) = (g_169 , g_170);
        }
        for (l_39 = 0; (l_39 <= 20); l_39 = safe_add_func_uint32_t_u_u(l_39, 8))
        { 
            uint32_t l_183 = 3UL;
            int8_t *l_197 = (void*)0;
            int8_t *l_198 = &g_199;
            uint16_t ***l_206 = &g_170;
            int32_t * const l_214 = (void*)0;
            int16_t * const * const  volatile * volatile *l_220[3];
            int i;
            for (i = 0; i < 3; i++)
                l_220[i] = &g_218[1];
            if ((((safe_rshift_func_int64_t_s_u(((safe_sub_func_int32_t_s_s((safe_sub_func_uint8_t_u_u((safe_rshift_func_uint64_t_u_s(0x55C3D3C4AB018868LL, 20)), (((l_183 , (safe_lshift_func_int32_t_s_u((safe_lshift_func_int32_t_s_s(((g_61[1][4] , (safe_mod_func_int16_t_s_s(((safe_add_func_int64_t_s_s((l_192 ^ ((*l_198) = ((-1L) == (((*g_103) |= (safe_div_func_uint16_t_u_u(l_183, l_183))) > (safe_rshift_func_int32_t_s_u((((g_124[5][2][0] = 0x03F7L) , g_61[0][3]) , 1L), 29)))))), l_192)) ^ g_67), l_183))) >= l_183), g_47)), l_183))) == l_183) > l_192))), g_33)) == g_164), 1)) ^ g_43[8][7][2]) > 253UL))
            { 
                uint32_t l_202 = 1UL;
                int32_t **l_211 = &l_163[1];
                int32_t *l_212 = &g_67;
                (*l_212) ^= (safe_add_func_uint8_t_u_u((l_202 == 0x444261DAL), (((g_59 , (~(safe_mod_func_uint8_t_u_u(((void*)0 == l_206), (((safe_sub_func_uint16_t_u_u(((0xDBL == ((safe_div_func_uint64_t_u_u((((*l_211) = &g_164) != (void*)0), ((-6L) || 4294967295UL))) <= (-7L))) && g_159.f0), (*g_103))) | l_42) && 0xF9L))))) < (**g_170)) ^ l_183)));
                if (g_59.f0)
                    continue;
            }
            else
            { 
                if (g_2)
                    goto lbl_213;
                (*g_215) = l_214;
                return g_217;
            }
            l_221 = g_218[1];
        }
        l_228 = (safe_add_func_int8_t_s_s((l_225 == (void*)0), (safe_lshift_func_int8_t_s_s(0L, 6))));
        for (g_2 = 0; (g_2 < 12); ++g_2)
        { 
            union U2 **l_233[10][6][4] = {{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]}},{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]}},{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]}},{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]}},{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]}},{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]}},{{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][1][0]},{&l_231[0][4][3],&l_231[2][0][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[0][4][3],&l_231[2][1][0],&l_231[2][1][0],&l_231[2][0][0]},{&l_231[2][1][0],&l_231[2][0][0],&l_231[2][1][0],(void*)0}},{{&l_231[2][1][0],&l_231[2][1][0],&l_231[0][4][3],&l_231[2][1][0]},{&l_231[2][1][0],(void*)0,&l_231[2][1][0],&l_231[2][1][0]},{&l_231[2][1][0],&l_231[2][1][0],&l_231[2][1][0],(void*)0},{&l_231[2][1][0],&l_231[2][1][0],&l_231[0][4][3],&l_231[2][1][0]},{&l_231[2][1][0],(void*)0,&l_231[2][1][0],&l_231[2][1][0]},{&l_231[2][1][0],&l_231[2][1][0],&l_231[2][1][0],(void*)0}},{{&l_231[2][1][0],&l_231[2][1][0],&l_231[0][4][3],&l_231[2][1][0]},{&l_231[2][1][0],(void*)0,&l_231[2][1][0],&l_231[2][1][0]},{&l_231[2][1][0],&l_231[2][1][0],&l_231[2][1][0],(void*)0},{&l_231[2][1][0],&l_231[2][1][0],&l_231[0][4][3],&l_231[2][1][0]},{&l_231[2][1][0],(void*)0,&l_231[2][1][0],&l_231[2][1][0]},{&l_231[2][1][0],&l_231[2][1][0],&l_231[2][1][0],(void*)0}},{{&l_231[2][1][0],&l_231[2][1][0],&l_231[0][4][3],&l_231[2][1][0]},{&l_231[2][1][0],(void*)0,&l_231[2][1][0],&l_231[2][1][0]},{&l_231[2][1][0],&l_231[2][1][0],&l_231[2][1][0],(void*)0},{&l_231[2][1][0],&l_231[2][1][0],&l_231[0][4][3],&l_231[2][1][0]},{&l_231[2][1][0],(void*)0,&l_231[2][1][0],&l_231[2][1][0]},{&l_231[2][1][0],&l_231[2][1][0],&l_231[2][1][0],(void*)0}}};
            int32_t l_236[8][9][1] = {{{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L}},{{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)}},{{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L}},{{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)}},{{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L}},{{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)}},{{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L}},{{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)},{0x82DFFE48L},{(-1L)}}};
            int i, j, k;
            g_234 = l_231[2][1][0];
            if (l_236[1][8][0])
                continue;
        }
    }
    (**g_215) = (**g_215);
    return g_217;
}



static union U5  func_8(uint64_t  p_9, uint8_t * p_10)
{ 
    uint32_t l_77[8] = {3UL,3UL,3UL,3UL,3UL,3UL,3UL,3UL};
    uint8_t *l_80 = (void*)0;
    uint32_t l_92 = 5UL;
    int32_t l_93[8] = {0x57718C4EL,0x57718C4EL,0x57718C4EL,0x57718C4EL,0x57718C4EL,0x57718C4EL,0x57718C4EL,0x57718C4EL};
    int32_t *l_94 = &g_57.f3;
    int32_t *l_95 = &g_67;
    uint16_t *l_98 = (void*)0;
    int16_t *l_100 = &g_101;
    int16_t **l_99[4][6] = {{&l_100,&l_100,&l_100,&l_100,&l_100,&l_100},{&l_100,&l_100,&l_100,&l_100,&l_100,&l_100},{&l_100,&l_100,&l_100,&l_100,&l_100,&l_100},{&l_100,&l_100,&l_100,&l_100,&l_100,&l_100}};
    int16_t *l_102 = &g_101;
    uint32_t *l_104 = (void*)0;
    uint32_t *l_105 = (void*)0;
    uint32_t *l_106[5][2][10] = {{{&l_92,&g_2,&l_92,&g_2,&l_92,&g_2,&l_77[5],&l_92,&l_92,&g_2},{&l_92,&l_92,&l_92,&g_2,(void*)0,&l_92,&g_2,&l_92,(void*)0,&g_2}},{{&l_77[7],&l_92,&l_77[7],&g_2,&l_92,&l_92,&l_77[5],&l_92,&l_92,&g_2},{&l_92,&l_92,&l_92,&g_2,(void*)0,&l_92,&g_2,&l_92,(void*)0,&g_2}},{{&l_77[7],&l_92,&l_77[7],&g_2,&l_92,&l_92,&l_77[5],&l_92,&l_92,&g_2},{&l_92,&l_92,&l_92,&g_2,(void*)0,&l_92,&g_2,&l_92,(void*)0,&g_2}},{{&l_77[7],&l_92,&l_77[7],&g_2,&l_92,&l_92,&l_77[5],&l_92,&l_92,&g_2},{&l_92,&l_92,&l_92,&g_2,(void*)0,&l_92,&g_2,&l_92,(void*)0,&g_2}},{{&l_77[7],&l_92,&l_77[7],&g_2,&l_92,&l_92,&l_77[5],&l_92,&l_92,&g_2},{&l_92,&l_92,&l_92,&g_2,(void*)0,&l_92,&g_2,&l_92,(void*)0,&g_2}}};
    int32_t l_107 = 1L;
    uint8_t l_139 = 0x7CL;
    union U5 l_162 = {0UL};
    int i, j, k;
    g_67 ^= (((safe_mul_func_int32_t_s_s((safe_add_func_uint16_t_u_u((safe_add_func_uint32_t_u_u((0UL != (((safe_add_func_uint8_t_u_u(l_77[7], (safe_add_func_uint8_t_u_u((l_80 == l_80), ((((g_57 , (safe_lshift_func_int8_t_s_u((((safe_sub_func_uint32_t_u_u((safe_mul_func_int32_t_s_s((((safe_add_func_int16_t_s_s(((g_2 < ((g_91 , l_77[7]) == l_92)) ^ g_4), g_33)) , g_43[4][1][2]) >= p_9), l_77[7])), l_93[7])) >= 0UL) || (-1L)), 2))) && p_9) , g_36) < 0xBC7FL))))) != l_93[7]) <= p_9)), (-1L))), p_9)), 4294967292UL)) == 0x4209ED79L) > g_47);
    if ((((((*l_95) = ((*l_94) = g_60.f0)) >= ((safe_add_func_int16_t_s_s(((void*)0 != l_98), ((l_102 = l_98) == (g_103 = &g_101)))) , p_9)) , 0L) ^ (((p_9 ^ ((l_107 ^= (l_77[7] ^ p_9)) > g_43[9][5][1])) , 0x8DL) <= p_9)))
    { 
        int16_t *l_122 = (void*)0;
        int32_t l_140[4][7] = {{1L,0x3DDF55D2L,0x3DDF55D2L,1L,1L,(-4L),1L},{0xEE7B83AFL,1L,1L,0xEE7B83AFL,0L,0xC12866A8L,0L},{1L,0x3DDF55D2L,0x3DDF55D2L,1L,1L,(-4L),1L},{0xEE7B83AFL,1L,1L,0xEE7B83AFL,0L,0xC12866A8L,0L}};
        const int64_t *l_158 = &g_38;
        int i, j;
        for (l_107 = 0; (l_107 < 12); l_107++)
        { 
            int32_t l_125 = 4L;
            int32_t *l_141 = &l_140[0][2];
            (*l_141) = (safe_sub_func_int32_t_s_s(((safe_lshift_func_uint8_t_u_u(((safe_sub_func_int16_t_s_s((((*g_103) != (((((safe_mod_func_int32_t_s_s(((*l_95) = (-7L)), (g_61[1][4].f3 = ((*l_94) &= (safe_sub_func_int16_t_s_s(((g_123 = l_122) != &g_124[3][2][0]), l_125)))))) == p_9) < (((safe_lshift_func_int64_t_s_s(((safe_sub_func_uint64_t_u_u((((safe_sub_func_int32_t_s_s((safe_rshift_func_int8_t_s_s((safe_rshift_func_uint32_t_u_u((safe_add_func_uint8_t_u_u(((*p_10) = 1UL), (~p_9))), g_2)), l_139)), l_125)) , p_9) == 0x44L), 0x86D5588B0772C01CLL)) == (-1L)), l_140[0][2])) == g_43[9][5][1]) > g_38)) | g_124[3][2][0]) < g_91.f0)) ^ g_43[6][4][0]), (*g_103))) < p_9), l_125)) == (-3L)), p_9));
        }
        l_140[0][2] ^= (g_57.f3 = ((18446744073709551612UL < (safe_add_func_int16_t_s_s(((safe_div_func_uint16_t_u_u((safe_div_func_uint8_t_u_u(g_2, (safe_lshift_func_uint16_t_u_s((&g_67 == (void*)0), 13)))), (((+(safe_add_func_int8_t_s_s(0x8DL, (*p_10)))) | ((g_157 = ((g_155 , ((((*l_94) != (~((*l_95) = 4294967286UL))) & 0UL) , g_47)) , (void*)0)) == l_158)) , 0x2D5CL))) | p_9), 0x5F2BL))) & 0UL));
    }
    else
    { 
        return g_159;
    }
    (*l_94) &= (safe_mul_func_uint32_t_u_u(g_2, (*l_95)));
    return l_162;
}



static int32_t  func_15(const uint64_t  p_16, uint8_t * p_17)
{ 
    int32_t *l_66[9];
    uint16_t l_68 = 0x651BL;
    int i;
    for (i = 0; i < 9; i++)
        l_66[i] = &g_67;
    g_67 |= (g_57 , p_16);
    return l_68;
}



static uint64_t  func_18(int8_t  p_19, uint8_t * p_20, int32_t  p_21, int16_t  p_22)
{ 
    uint64_t l_56 = 0UL;
    uint32_t *l_62 = &g_61[1][4].f3;
    uint16_t *l_63[5] = {&g_33,&g_33,&g_33,&g_33,&g_33};
    int32_t l_64 = 0L;
    int32_t l_65 = 0L;
    int i;
    l_65 = (safe_lshift_func_uint16_t_u_s((l_64 = ((~(g_47 = 18446744073709551606UL)) | ((0x11E78C19L == (safe_mul_func_uint64_t_u_u((safe_sub_func_int64_t_s_s((safe_lshift_func_uint32_t_u_u((safe_lshift_func_int32_t_s_s((((p_22 , ((((l_56 ^ 0x29581CA5L) == (g_57 , (safe_unary_minus_func_uint32_t_u(((g_59 , g_60) , ((*l_62) = (g_61[1][4] , 0UL))))))) != l_56) && p_22)) , (-1L)) >= p_22), p_19)), l_56)), g_36)), g_43[9][5][1]))) | 0x81B7L))), l_56));
    for (p_22 = 2; (p_22 >= 0); p_22 -= 1)
    { 
        return g_43[1][5][2];
    }
    return l_65;
}





int main (int argc, char* argv[])
{
    int i, j, k;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_2, "g_2", print_hash_value);
    transparent_crc(g_4, "g_4", print_hash_value);
    transparent_crc(g_33, "g_33", print_hash_value);
    transparent_crc(g_36, "g_36", print_hash_value);
    transparent_crc(g_38, "g_38", print_hash_value);
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 8; j++)
        {
            for (k = 0; k < 3; k++)
            {
                transparent_crc(g_43[i][j][k], "g_43[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    transparent_crc(g_47, "g_47", print_hash_value);
    transparent_crc(g_59.f0, "g_59.f0", print_hash_value);
    transparent_crc(g_60.f0, "g_60.f0", print_hash_value);
    transparent_crc(g_67, "g_67", print_hash_value);
    transparent_crc(g_91.f0, "g_91.f0", print_hash_value);
    transparent_crc(g_101, "g_101", print_hash_value);
    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 4; j++)
        {
            for (k = 0; k < 1; k++)
            {
                transparent_crc(g_124[i][j][k], "g_124[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    transparent_crc(g_155.f0, "g_155.f0", print_hash_value);
    transparent_crc(g_159.f0, "g_159.f0", print_hash_value);
    transparent_crc(g_164, "g_164", print_hash_value);
    transparent_crc(g_169.f0, "g_169.f0", print_hash_value);
    transparent_crc(g_199, "g_199", print_hash_value);
    transparent_crc(g_217.f0, "g_217.f0", print_hash_value);
    transparent_crc(g_217.f1, "g_217.f1", print_hash_value);
    transparent_crc(g_217.f2, "g_217.f2", print_hash_value);
    transparent_crc(g_217.f3, "g_217.f3", print_hash_value);
    transparent_crc(g_217.f4, "g_217.f4", print_hash_value);
    transparent_crc(g_217.f5, "g_217.f5", print_hash_value);
    transparent_crc(g_217.f6, "g_217.f6", print_hash_value);
    transparent_crc(g_235.f0, "g_235.f0", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
