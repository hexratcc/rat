// expect: 0
// include-dir: .
// output:
//| checksum = 144CA3BC
// Options:   --seed 285 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed285.c
#include "csmith.h"


static long __undefined;


union U1 {
   int8_t  f0;
   const volatile int32_t  f1;
   volatile uint32_t  f2;
   int64_t  f3;
   uint32_t  f4;
};


static int32_t g_2 = 1L;
static int16_t g_34 = 6L;
static int32_t g_36[7] = {0x47AA2967L,0x955F1BB1L,0x47AA2967L,0x47AA2967L,0x955F1BB1L,0x47AA2967L,0x47AA2967L};
static int32_t * volatile g_35 = &g_36[2];
static union U1 g_40 = {0x78L};



static union U1  func_1(void);
static int32_t * func_5(const uint8_t  p_6, uint16_t  p_7, int32_t * const  p_8, int32_t * p_9);
static int32_t * func_10(int32_t * p_11);
static int32_t * func_12(const int32_t  p_13);




static union U1  func_1(void)
{ 
    for (g_2 = (-23); (g_2 <= 15); ++g_2)
    { 
        const int32_t l_14 = 0x3E7ED6F1L;
        int32_t *l_39 = &g_36[2];
        int32_t **l_38 = &l_39;
        (*l_38) = func_5(g_2, g_2, ((*l_38) = func_10(func_12(l_14))), &g_2);
        for (g_34 = 0; g_34 < 7; g_34 += 1)
        {
            g_36[g_34] = 0L;
        }
    }
    return g_40;
}



static int32_t * func_5(const uint8_t  p_6, uint16_t  p_7, int32_t * const  p_8, int32_t * p_9)
{ 
    return &g_2;
}



static int32_t * func_10(int32_t * p_11)
{ 
    int32_t *l_37[3];
    int i;
    for (i = 0; i < 3; i++)
        l_37[i] = &g_36[2];
    return l_37[0];
}



static int32_t * func_12(const int32_t  p_13)
{ 
    int32_t l_24 = 0x280643B8L;
    int16_t *l_33 = &g_34;
    (*g_35) = (safe_rshift_func_uint64_t_u_u(g_2, (safe_sub_func_uint8_t_u_u((+(safe_mul_func_int16_t_s_s((p_13 != ((safe_div_func_int64_t_s_s(p_13, ((0xB919L < (l_24 >= 0x77EBD004DDE9AB5CLL)) & ((safe_mul_func_int64_t_s_s(((safe_mod_func_uint32_t_u_u(g_2, (safe_add_func_uint16_t_u_u(g_2, ((*l_33) = ((safe_mul_func_uint8_t_u_u(g_2, p_13)) > p_13)))))) >= g_2), 0x1C8B9BA5E0B2F67ALL)) , 0xCE1A812CL)))) | g_2)), (-4L)))), 0xCDL))));
    return &g_2;
}





int main (int argc, char* argv[])
{
    int i;
    int print_hash_value = 0;
    if (argc == 2 && strcmp(argv[1], "1") == 0) print_hash_value = 1;
    platform_main_begin();
    crc32_gentab();
    func_1();
    transparent_crc(g_2, "g_2", print_hash_value);
    transparent_crc(g_34, "g_34", print_hash_value);
    for (i = 0; i < 7; i++)
    {
        transparent_crc(g_36[i], "g_36[i]", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_40.f0, "g_40.f0", print_hash_value);
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
