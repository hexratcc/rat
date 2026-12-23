// expect: 0
// include-dir: .
// output:
//| checksum = 5E58071F
// Options:   --seed 334 --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seed334.c
#include "csmith.h"


static long __undefined;


struct S0 {
   volatile int16_t  f0;
   int32_t  f1;
   uint32_t  f2;
   volatile uint8_t  f3;
   volatile int8_t  f4;
   uint8_t  f5;
   volatile uint32_t  f6;
   int8_t  f7;
   volatile int16_t  f8;
   volatile int16_t  f9;
};

struct S3 {
   const volatile unsigned f0 : 10;
   signed f1 : 25;
   signed f2 : 20;
   unsigned f3 : 31;
   signed f4 : 14;
   volatile unsigned f5 : 14;
   volatile unsigned f6 : 23;
   signed f7 : 31;
   int8_t  f8;
   signed f9 : 2;
};

union U4 {
   uint32_t  f0;
};


static volatile int32_t g_3 = 8L;
static int32_t g_4 = (-9L);
static int32_t g_5 = 9L;
static int32_t g_9 = 0xC2489102L;
static uint16_t g_14 = 65535UL;
static uint32_t g_23 = 0x46552DEDL;
static uint8_t g_36[6][1] = {{2UL},{250UL},{2UL},{250UL},{2UL},{250UL}};
static struct S0 g_42 = {-7L,5L,0xEAA473ECL,250UL,8L,8UL,0UL,1L,0L,-1L};
static uint8_t * volatile g_43 = (void*)0;
static uint8_t *g_48 = &g_36[3][0];
static uint8_t *g_49 = &g_36[0][0];
static int64_t g_52[9][4][7] = {{{1L,0xD34EA093EA4B5445LL,0L,(-10L),0xD34EA093EA4B5445LL,(-5L),0L},{0xA24CD7C0820F6120LL,(-1L),0xBF48DF11712D94B8LL,0xA67D55137C5FD538LL,0xA67D55137C5FD538LL,0xBF48DF11712D94B8LL,(-1L)},{0x4743E03EB41E2253LL,0L,(-5L),0xD34EA093EA4B5445LL,(-10L),0L,0xD34EA093EA4B5445LL},{0x20CFA8270AEE99EALL,0x9CA02B236EDAE8E3LL,0xBE9C2C51C80F86AELL,0xBBB2392579B7B7A4LL,0x92F0D9F09F7ADB23LL,0xB4D6242281945549LL,0x29228E1FC50AAA13LL}},{{(-1L),0x4743E03EB41E2253LL,5L,0xD34EA093EA4B5445LL,(-3L),0xE059069C78C3D28BLL,0xBDD559FE4D3D82F8LL},{0xE2A06A03D0BAECBALL,0x29228E1FC50AAA13LL,(-4L),0xA67D55137C5FD538LL,(-4L),1L,0xBE9C2C51C80F86AELL},{0x2B755D73B7D9658ALL,1L,0xE059069C78C3D28BLL,1L,0x1200BAF9C35C0EDELL,0L,0x114349BA410498C5LL},{0x20CFA8270AEE99EALL,0x494CAA1C64AC225CLL,0xA67D55137C5FD538LL,0xB4D6242281945549LL,(-4L),(-1L),0xBBB2392579B7B7A4LL}},{{0xC51C8BDC662BFFD6LL,0x114349BA410498C5LL,0xE059069C78C3D28BLL,0xC51C8BDC662BFFD6LL,1L,0x7A9F478261C1CA36LL,1L},{0L,(-2L),0x564CE3E23DE179BCLL,0x564CE3E23DE179BCLL,(-2L),0L,0xBF48DF11712D94B8LL},{0L,0L,(-1L),0x1200BAF9C35C0EDELL,1L,(-1L),0xC51C8BDC662BFFD6LL},{(-2L),0xBF48DF11712D94B8LL,0x05FD73FCFB248F24LL,(-4L),0x564CE3E23DE179BCLL,0x22B26CBFC796D631LL,(-4L)}},{{0x7A9F478261C1CA36LL,0L,0x2B755D73B7D9658ALL,1L,1L,0x114349BA410498C5LL,0x114349BA410498C5LL},{(-1L),(-2L),(-1L),(-2L),(-1L),0xA67D55137C5FD538LL,0x20CFA8270AEE99EALL},{(-5L),0x114349BA410498C5LL,1L,1L,1L,5L,(-5L)},{(-9L),0x494CAA1C64AC225CLL,0xBF48DF11712D94B8LL,0x564CE3E23DE179BCLL,0x20CFA8270AEE99EALL,0x15C07A264E934167LL,1L}},{{(-5L),1L,0L,1L,(-1L),(-1L),(-1L)},{(-1L),1L,1L,(-1L),0x15C07A264E934167LL,(-9L),0xB4D6242281945549LL},{0x7A9F478261C1CA36LL,(-10L),0L,1L,(-10L),4L,5L},{(-2L),0x29228E1FC50AAA13LL,(-1L),0x20CFA8270AEE99EALL,0xBE9C2C51C80F86AELL,(-1L),0xB4D6242281945549LL}},{{0L,5L,0x7A9F478261C1CA36LL,(-1L),1L,1L,(-1L)},{0L,(-1L),0L,0x15C07A264E934167LL,0x29228E1FC50AAA13LL,1L,1L},{0xC51C8BDC662BFFD6LL,0L,(-1L),(-10L),0L,0L,(-5L)},{0x20CFA8270AEE99EALL,1L,0x22B26CBFC796D631LL,0xBE9C2C51C80F86AELL,0x564CE3E23DE179BCLL,1L,0x20CFA8270AEE99EALL}},{{0x2B755D73B7D9658ALL,0x1200BAF9C35C0EDELL,0x114349BA410498C5LL,1L,(-5L),1L,0x114349BA410498C5LL},{0xBE9C2C51C80F86AELL,0xBE9C2C51C80F86AELL,0xA67D55137C5FD538LL,0x29228E1FC50AAA13LL,0xBBB2392579B7B7A4LL,(-1L),(-4L)},{0L,0x114349BA410498C5LL,5L,0L,1L,4L,0xC51C8BDC662BFFD6LL},{0L,0xBBB2392579B7B7A4LL,0x15C07A264E934167LL,0x564CE3E23DE179BCLL,0xBBB2392579B7B7A4LL,(-9L),0xBF48DF11712D94B8LL}},{{(-10L),1L,(-1L),(-5L),(-5L),(-1L),1L},{(-4L),0xBF48DF11712D94B8LL,(-9L),0xBBB2392579B7B7A4LL,0x564CE3E23DE179BCLL,0x15C07A264E934167LL,0xBBB2392579B7B7A4LL},{0x7A9F478261C1CA36LL,0xC51C8BDC662BFFD6LL,4L,1L,0L,5L,0x114349BA410498C5LL},{0xB4D6242281945549LL,(-4L),(-1L),0xBBB2392579B7B7A4LL,0x29228E1FC50AAA13LL,0xA67D55137C5FD538LL,0xBE9C2C51C80F86AELL}},{{0x1200BAF9C35C0EDELL,0x114349BA410498C5LL,1L,(-5L),1L,0x114349BA410498C5LL,0x1200BAF9C35C0EDELL},{0x03B3C44AE9DA5FDELL,0L,0xA67D55137C5FD538LL,(-1L),0x05FD73FCFB248F24LL,0x92F0D9F09F7ADB23LL,0xE2A06A03D0BAECBALL},{0x7A9F478261C1CA36LL,0x2B755D73B7D9658ALL,(-5L),5L,1L,1L,1L},{1L,0xE2A06A03D0BAECBALL,0xA67D55137C5FD538LL,1L,0x9CA02B236EDAE8E3LL,0xA24CD7C0820F6120LL,1L}}};
static uint8_t *g_72 = &g_36[0][0];
static uint8_t **g_71 = &g_72;
static int16_t g_80[7][4] = {{0xF557L,0x579CL,0xF557L,0L},{0xF557L,0L,0L,0xF557L},{0xE0EBL,0L,0x4417L,0L},{0L,0x579CL,0x4417L,0x4417L},{0xE0EBL,0xE0EBL,0L,0x4417L},{0xF557L,0x579CL,0xF557L,0L},{0xF557L,0L,0L,0xF557L}};
static int16_t g_82 = 0xBE94L;
static int32_t g_85[7][1][8] = {{{0xD0E5225BL,0xD0E5225BL,0x54D64703L,0xC89D979AL,0xD0E5225BL,0x05853257L,0xC89D979AL,0xC89D979AL}},{{(-9L),0xD0E5225BL,0xB4B26C24L,0xB4B26C24L,0xD0E5225BL,(-9L),0xB4B26C24L,0xC89D979AL}},{{0xD0E5225BL,(-9L),0xB4B26C24L,0xC89D979AL,(-9L),(-9L),0xC89D979AL,0xB4B26C24L}},{{0xD0E5225BL,0xD0E5225BL,0x54D64703L,0xC89D979AL,0xD0E5225BL,0x05853257L,0xC89D979AL,0xC89D979AL}},{{(-9L),0xD0E5225BL,0xB4B26C24L,0xB4B26C24L,0xD0E5225BL,(-9L),0xB4B26C24L,0xC89D979AL}},{{0xD0E5225BL,(-9L),0xB4B26C24L,0xC89D979AL,(-9L),(-9L),0xC89D979AL,0xB4B26C24L}},{{0xD0E5225BL,0xD0E5225BL,0x54D64703L,0xC89D979AL,0xD0E5225BL,0x05853257L,0xC89D979AL,0xC89D979AL}}};
static int32_t g_86 = 0x2BBFD28FL;
static int32_t *g_94[5] = {&g_9,&g_9,&g_9,&g_9,&g_9};
static int32_t ** volatile g_96[1] = {&g_94[1]};
static int32_t ** volatile g_97 = &g_94[4];
static int32_t *g_101 = &g_42.f1;
static struct S0 g_131 = {0xAE0BL,-1L,0xAE182EB9L,0x60L,8L,0x1CL,0x61D4BFA9L,0x29L,-3L,0xDCBDL};
static struct S0 g_132 = {1L,6L,0UL,1UL,0x00L,0x47L,4294967295UL,9L,0x72FBL,0x4AD5L};
static struct S0 g_133 = {0x0B64L,-4L,1UL,0xF7L,0xC6L,1UL,0x8B097E5DL,-1L,0xF248L,0xD3C9L};
static struct S0 g_134[2] = {{0xEA91L,0x55C12C6CL,18446744073709551615UL,255UL,1L,0x1FL,0xA926A063L,0x5AL,7L,1L},{0xEA91L,0x55C12C6CL,18446744073709551615UL,255UL,1L,0x1FL,0xA926A063L,0x5AL,7L,1L}};
static struct S0 g_135[5] = {{-8L,8L,1UL,0UL,0xF1L,0xFCL,0xF5E6F335L,1L,1L,0xE77BL},{-8L,8L,1UL,0UL,0xF1L,0xFCL,0xF5E6F335L,1L,1L,0xE77BL},{-8L,8L,1UL,0UL,0xF1L,0xFCL,0xF5E6F335L,1L,1L,0xE77BL},{-8L,8L,1UL,0UL,0xF1L,0xFCL,0xF5E6F335L,1L,1L,0xE77BL},{-8L,8L,1UL,0UL,0xF1L,0xFCL,0xF5E6F335L,1L,1L,0xE77BL}};
static struct S0 g_136 = {0x2E74L,1L,0UL,0x74L,4L,1UL,4UL,0x14L,0xFEC1L,0xD602L};
static struct S0 *g_130[7][3] = {{&g_136,(void*)0,&g_136},{(void*)0,(void*)0,&g_131},{&g_133,(void*)0,&g_133},{(void*)0,&g_131,&g_131},{&g_136,(void*)0,&g_136},{(void*)0,(void*)0,&g_131},{&g_133,(void*)0,&g_133}};
static volatile struct S3 g_151[7] = {{31,5743,-804,37743,66,87,1895,43598,0L,0},{31,5743,-804,37743,66,87,1895,43598,0L,0},{31,5743,-804,37743,66,87,1895,43598,0L,0},{31,5743,-804,37743,66,87,1895,43598,0L,0},{31,5743,-804,37743,66,87,1895,43598,0L,0},{31,5743,-804,37743,66,87,1895,43598,0L,0},{31,5743,-804,37743,66,87,1895,43598,0L,0}};
static uint32_t g_160 = 0x29E6F036L;
static volatile union U4 g_163[6][9] = {{{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{18446744073709551615UL},{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{0xE00C26BEL},{0xE00C26BEL}},{{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{18446744073709551615UL},{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{0xE00C26BEL},{0xE00C26BEL}},{{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{18446744073709551615UL},{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{0xE00C26BEL},{0xE00C26BEL}},{{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{18446744073709551615UL},{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{0xE00C26BEL},{0xE00C26BEL}},{{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{18446744073709551615UL},{18446744073709551615UL},{0xE4FC8B53L},{18446744073709551615UL},{0xE00C26BEL},{0x9F06A960L}},{{0xE00C26BEL},{0xF46DC24EL},{18446744073709551615UL},{0xE00C26BEL},{18446744073709551615UL},{0xF46DC24EL},{0xE00C26BEL},{0x9F06A960L},{0x9F06A960L}}};
static struct S3 g_172 = {12,2426,-180,32802,43,96,950,-40177,0xE0L,1};
static struct S3 *g_174 = &g_172;
static struct S3 ** volatile g_173 = &g_174;
static volatile struct S3 g_182 = {5,-5660,-708,46322,8,102,1907,-14053,0x47L,1};
static uint8_t g_187 = 2UL;
static int32_t g_207 = (-3L);
static uint64_t g_209[9][8][3] = {{{0x3B3BA48C5682B594LL,0xA63C90750858C524LL,0xF580B7B11ED50EA0LL},{0x36FFD87232308F0ALL,1UL,18446744073709551615UL},{0x06726C21DDFA2F97LL,0xF580B7B11ED50EA0LL,4UL},{0x36FFD87232308F0ALL,5UL,0xB2535BE3E966DBC2LL},{0x3B3BA48C5682B594LL,0x81E34F487100C481LL,0x81E34F487100C481LL},{4UL,18446744073709551615UL,1UL},{0x92A369F491A405F3LL,0x06726C21DDFA2F97LL,0x246273A6DB6308C6LL},{1UL,0xEA9584E6BC05B624LL,1UL}},{{0UL,0xF712A38A6AAD285BLL,0UL},{0xC4D4A3C987117255LL,0xEA9584E6BC05B624LL,8UL},{0x895C0AAC95829EE7LL,0x06726C21DDFA2F97LL,0x3B3BA48C5682B594LL},{18446744073709551615UL,18446744073709551615UL,0xEA9584E6BC05B624LL},{0UL,0x81E34F487100C481LL,0xD1068E37E6B1B2DDLL},{1UL,5UL,0x307B5E04BFAF6BFFLL},{0xD1068E37E6B1B2DDLL,0xF580B7B11ED50EA0LL,0x895C0AAC95829EE7LL},{18446744073709551608UL,1UL,0x307B5E04BFAF6BFFLL}},{{0xB811BF82B2137453LL,0xA63C90750858C524LL,0xD1068E37E6B1B2DDLL},{0xEA9584E6BC05B624LL,0x36FFD87232308F0ALL,0xEA9584E6BC05B624LL},{1UL,0xE486C57CDE4736B5LL,0x3B3BA48C5682B594LL},{18446744073709551615UL,18446744073709551615UL,8UL},{0xE486C57CDE4736B5LL,0x895C0AAC95829EE7LL,0UL},{0xEA5D3A2AA089002FLL,8UL,1UL},{0xE486C57CDE4736B5LL,0x44D6ADBE684CF5DCLL,0x246273A6DB6308C6LL},{18446744073709551615UL,1UL,1UL}},{{1UL,0UL,0x81E34F487100C481LL},{0xEA9584E6BC05B624LL,0xEA5D3A2AA089002FLL,0xB2535BE3E966DBC2LL},{0xB811BF82B2137453LL,0x92A369F491A405F3LL,4UL},{18446744073709551608UL,0x4B698C00AAD98337LL,18446744073709551615UL},{0xD1068E37E6B1B2DDLL,0x92A369F491A405F3LL,0xF580B7B11ED50EA0LL},{1UL,0xEA5D3A2AA089002FLL,18446744073709551615UL},{0UL,0UL,0x92A369F491A405F3LL},{18446744073709551615UL,1UL,0xC4D4A3C987117255LL}},{{0x895C0AAC95829EE7LL,0x44D6ADBE684CF5DCLL,0x3DD2467AC9B6341CLL},{0xC4D4A3C987117255LL,8UL,1UL},{0UL,0x895C0AAC95829EE7LL,0x3DD2467AC9B6341CLL},{1UL,18446744073709551615UL,0xC4D4A3C987117255LL},{0x92A369F491A405F3LL,0xE486C57CDE4736B5LL,0x92A369F491A405F3LL},{4UL,0x36FFD87232308F0ALL,18446744073709551615UL},{0x3B3BA48C5682B594LL,0xA63C90750858C524LL,0xF580B7B11ED50EA0LL},{0x36FFD87232308F0ALL,1UL,18446744073709551615UL}},{{0x06726C21DDFA2F97LL,0xF580B7B11ED50EA0LL,4UL},{0x36FFD87232308F0ALL,5UL,0xB2535BE3E966DBC2LL},{0x3B3BA48C5682B594LL,0x81E34F487100C481LL,0x81E34F487100C481LL},{4UL,18446744073709551615UL,1UL},{0x92A369F491A405F3LL,0x06726C21DDFA2F97LL,0x246273A6DB6308C6LL},{1UL,0xEA9584E6BC05B624LL,1UL},{0UL,0xF712A38A6AAD285BLL,0UL},{0xC4D4A3C987117255LL,0xEA9584E6BC05B624LL,8UL}},{{0x895C0AAC95829EE7LL,0x06726C21DDFA2F97LL,0x3B3BA48C5682B594LL},{18446744073709551615UL,18446744073709551615UL,0xEA9584E6BC05B624LL},{0UL,0x81E34F487100C481LL,0xD1068E37E6B1B2DDLL},{1UL,5UL,0x307B5E04BFAF6BFFLL},{0xD1068E37E6B1B2DDLL,0xF580B7B11ED50EA0LL,0x895C0AAC95829EE7LL},{18446744073709551608UL,1UL,0x307B5E04BFAF6BFFLL},{0xB811BF82B2137453LL,0xA63C90750858C524LL,0xD1068E37E6B1B2DDLL},{0xEA9584E6BC05B624LL,0x36FFD87232308F0ALL,0xEA9584E6BC05B624LL}},{{1UL,0xE486C57CDE4736B5LL,0x3B3BA48C5682B594LL},{18446744073709551615UL,18446744073709551615UL,8UL},{0xE486C57CDE4736B5LL,0x895C0AAC95829EE7LL,0UL},{0xEA5D3A2AA089002FLL,8UL,1UL},{0xE486C57CDE4736B5LL,0x246273A6DB6308C6LL,0x895C0AAC95829EE7LL},{0xEA9584E6BC05B624LL,18446744073709551615UL,18446744073709551615UL},{0x44D6ADBE684CF5DCLL,0UL,0UL},{4UL,1UL,1UL}},{{4UL,1UL,0xD1068E37E6B1B2DDLL},{0xA2C9F24EA310EAAELL,0x307B5E04BFAF6BFFLL,18446744073709551608UL},{0x3B3BA48C5682B594LL,1UL,0xB811BF82B2137453LL},{0xEA5D3A2AA089002FLL,1UL,0xEA9584E6BC05B624LL},{0UL,0UL,1UL},{18446744073709551608UL,18446744073709551615UL,18446744073709551615UL},{0x06726C21DDFA2F97LL,0x246273A6DB6308C6LL,0xE486C57CDE4736B5LL},{18446744073709551615UL,1UL,0xEA5D3A2AA089002FLL}}};



static uint8_t  func_1(void);
static int32_t * func_6(uint32_t  p_7);
static int32_t * func_17(uint8_t  p_18, uint32_t  p_19, int32_t * p_20, uint32_t  p_21, int8_t  p_22);
static int64_t  func_26(int64_t  p_27, int32_t * p_28);




static uint8_t  func_1(void)
{ 
    int32_t l_2[10];
    int32_t *l_100 = &g_42.f1;
    int8_t *l_103 = (void*)0;
    int8_t *l_104 = &g_42.f7;
    int32_t l_137[1];
    int32_t l_161 = 0xD9FA13DBL;
    int16_t l_162 = 3L;
    uint16_t *l_168[6][1] = {{&g_14},{&g_14},{&g_14},{&g_14},{&g_14},{&g_14}};
    uint8_t l_176 = 0x88L;
    int32_t **l_188 = &l_100;
    uint64_t *l_208 = &g_209[3][1][2];
    int64_t l_210 = 0x55880D6DFFD78A4FLL;
    int16_t l_211 = 0L;
    int8_t l_212 = 0x9CL;
    int i, j;
    for (i = 0; i < 10; i++)
        l_2[i] = (-10L);
    for (i = 0; i < 1; i++)
        l_137[i] = 0xA2B03852L;
    for (g_4 = 9; (g_4 >= 0); g_4 -= 1)
    { 
        int32_t *l_102[9][1][6] = {{{&g_5,&l_2[9],(void*)0,&g_5,(void*)0,&l_2[9]}},{{&g_4,&l_2[8],&g_4,&g_5,&l_2[8],(void*)0}},{{&g_5,(void*)0,&g_4,&g_4,&l_2[9],&l_2[9]}},{{&g_9,(void*)0,(void*)0,&g_9,&l_2[8],&g_4}},{{&g_9,&l_2[8],&g_4,&g_4,(void*)0,&g_4}},{{&g_5,&l_2[9],(void*)0,&g_5,(void*)0,&l_2[9]}},{{&g_4,&l_2[8],&g_4,&g_5,&l_2[8],(void*)0}},{{&g_5,(void*)0,&g_4,&g_4,&l_2[9],&l_2[9]}},{{&g_9,(void*)0,(void*)0,&g_9,&l_2[8],&g_4}}};
        uint8_t **l_118[8][4] = {{(void*)0,&g_49,&g_49,(void*)0},{&g_49,(void*)0,&g_49,&g_49},{(void*)0,(void*)0,&g_48,(void*)0},{(void*)0,&g_49,&g_49,(void*)0},{&g_49,(void*)0,&g_49,&g_49},{(void*)0,(void*)0,&g_48,(void*)0},{(void*)0,&g_49,&g_49,(void*)0},{&g_49,(void*)0,&g_49,&g_49}};
        const uint32_t l_139 = 4294967287UL;
        int i, j, k;
    }
    (*l_188) = &l_137[0];
    (*g_101) = (((((((safe_lshift_func_int32_t_s_u(((**l_188) = (safe_rshift_func_uint16_t_u_u(((safe_add_func_uint16_t_u_u((safe_mod_func_uint32_t_u_u((g_172.f3 = (l_211 = ((safe_lshift_func_uint8_t_u_u((0x28B5C55E803D2FD9LL || ((0UL < ((g_163[0][6] , (**l_188)) >= 0xB8L)) , (((g_133.f0 , (safe_sub_func_uint16_t_u_u((((safe_lshift_func_int64_t_s_s((safe_add_func_int8_t_s_s((((*l_208) |= (g_9 <= (((**l_188) != ((((0x48A9L ^ g_132.f3) | (**g_71)) , g_207) , 0x64L)) < (*l_100)))) | g_131.f2), g_135[1].f1)), 32)) , l_210) , 0xAF4CL), 0UL))) == g_52[2][3][4]) , (*l_100)))), (**g_71))) <= 4UL))), l_212)), 0x4486L)) == 0L), 15))), 23)) & (**g_71)) != g_52[6][0][2]) || (**l_188)) >= 0x530F2090L) ^ 0xD4182CB1L) == l_161);
    (*l_188) = (*g_97);
    return (*g_72);
}



static int32_t * func_6(uint32_t  p_7)
{ 
    int32_t *l_8 = &g_9;
    int32_t *l_10[2];
    int64_t l_11 = 0L;
    int8_t l_12 = (-1L);
    int8_t l_13 = 0L;
    uint8_t *l_35 = &g_36[0][0];
    union U4 l_39 = {0x3C8F4383L};
    int64_t l_98 = 9L;
    int i;
    for (i = 0; i < 2; i++)
        l_10[i] = &g_9;
    g_14--;
    (*g_97) = func_17(p_7, g_23, (p_7 , l_8), (safe_add_func_int64_t_s_s(func_26((safe_mul_func_int16_t_s_s((safe_div_func_int16_t_s_s(((((246UL < (safe_div_func_uint8_t_u_u(((--(*l_35)) <= (p_7 & ((*l_8) = (l_39 , ((safe_div_func_uint16_t_u_u(((g_42 , (l_35 == g_43)) < (*l_8)), (*l_8))) >= 0x77L))))), 0xDAL))) == g_42.f1) <= g_4) & 8L), p_7)), p_7)), &g_5), g_42.f5)), g_42.f7);
    l_98 ^= (**g_97);
    return l_10[1];
}



static int32_t * func_17(uint8_t  p_18, uint32_t  p_19, int32_t * p_20, uint32_t  p_21, int8_t  p_22)
{ 
    uint8_t *l_46 = &g_42.f5;
    uint8_t **l_47[8][5][6] = {{{&l_46,&l_46,&l_46,&l_46,(void*)0,&l_46},{&l_46,&l_46,&l_46,&l_46,&l_46,(void*)0},{&l_46,&l_46,&l_46,(void*)0,(void*)0,(void*)0},{&l_46,&l_46,&l_46,&l_46,(void*)0,(void*)0},{&l_46,(void*)0,&l_46,&l_46,&l_46,(void*)0}},{{(void*)0,&l_46,&l_46,&l_46,&l_46,&l_46},{&l_46,&l_46,&l_46,&l_46,&l_46,(void*)0},{&l_46,&l_46,(void*)0,(void*)0,&l_46,(void*)0},{&l_46,&l_46,&l_46,&l_46,&l_46,(void*)0},{&l_46,(void*)0,(void*)0,&l_46,(void*)0,(void*)0}},{{&l_46,&l_46,&l_46,&l_46,&l_46,(void*)0},{(void*)0,(void*)0,&l_46,(void*)0,(void*)0,&l_46},{&l_46,(void*)0,&l_46,&l_46,&l_46,&l_46},{&l_46,(void*)0,&l_46,(void*)0,&l_46,&l_46},{&l_46,&l_46,&l_46,&l_46,&l_46,&l_46}},{{&l_46,(void*)0,&l_46,&l_46,&l_46,(void*)0},{&l_46,(void*)0,(void*)0,(void*)0,&l_46,&l_46},{&l_46,(void*)0,&l_46,&l_46,&l_46,&l_46},{&l_46,(void*)0,&l_46,(void*)0,&l_46,&l_46},{(void*)0,&l_46,&l_46,&l_46,&l_46,&l_46}},{{&l_46,(void*)0,(void*)0,&l_46,&l_46,(void*)0},{(void*)0,(void*)0,&l_46,(void*)0,(void*)0,&l_46},{&l_46,(void*)0,&l_46,&l_46,&l_46,&l_46},{&l_46,(void*)0,&l_46,(void*)0,&l_46,&l_46},{&l_46,&l_46,&l_46,&l_46,&l_46,&l_46}},{{&l_46,(void*)0,&l_46,&l_46,&l_46,(void*)0},{&l_46,(void*)0,(void*)0,(void*)0,&l_46,&l_46},{&l_46,(void*)0,&l_46,&l_46,&l_46,&l_46},{&l_46,(void*)0,&l_46,(void*)0,&l_46,&l_46},{(void*)0,&l_46,&l_46,&l_46,&l_46,&l_46}},{{&l_46,(void*)0,(void*)0,&l_46,&l_46,(void*)0},{(void*)0,(void*)0,&l_46,(void*)0,(void*)0,&l_46},{&l_46,(void*)0,&l_46,&l_46,&l_46,&l_46},{&l_46,(void*)0,&l_46,(void*)0,&l_46,&l_46},{&l_46,&l_46,&l_46,&l_46,&l_46,&l_46}},{{&l_46,(void*)0,&l_46,&l_46,&l_46,(void*)0},{&l_46,(void*)0,(void*)0,(void*)0,&l_46,&l_46},{&l_46,(void*)0,&l_46,&l_46,&l_46,&l_46},{&l_46,(void*)0,&l_46,(void*)0,&l_46,&l_46},{(void*)0,&l_46,&l_46,&l_46,&l_46,&l_46}}};
    int32_t l_50[10] = {0x44E821FDL,0xD15778C4L,1L,1L,0xD15778C4L,0x44E821FDL,0xD15778C4L,1L,1L,0xD15778C4L};
    int64_t *l_51 = &g_52[2][3][4];
    int8_t *l_67 = (void*)0;
    int8_t *l_68 = &g_42.f7;
    int8_t l_73 = 0L;
    uint16_t *l_76 = &g_14;
    uint32_t l_77 = 1UL;
    int32_t l_78 = 2L;
    int16_t *l_79 = &g_80[1][1];
    int16_t *l_81[2][8] = {{&g_82,&g_82,&g_82,&g_82,&g_82,&g_82,&g_82,&g_82},{&g_82,&g_82,&g_82,&g_82,&g_82,&g_82,&g_82,&g_82}};
    int32_t l_83 = 0x08A75D01L;
    uint16_t *l_84[1];
    struct S0 *l_95 = &g_42;
    int i, j, k;
    for (i = 0; i < 1; i++)
        l_84[i] = (void*)0;
    (*p_20) = ((g_86 = (((safe_add_func_uint64_t_u_u(((g_49 = (g_48 = l_46)) != &g_36[0][0]), ((g_85[4][0][2] = (g_42.f6 == ((((*l_51) ^= l_50[4]) ^ (safe_mul_func_int16_t_s_s((l_83 &= ((*l_79) = ((safe_sub_func_uint64_t_u_u(((safe_rshift_func_int8_t_s_u((((((safe_rshift_func_int16_t_s_u((((safe_add_func_int8_t_s_s((safe_mul_func_uint16_t_u_u(p_21, ((*l_76) = ((((*l_68) = l_50[4]) & ((safe_div_func_uint8_t_u_u(((g_71 = g_71) == (((((l_73 || (safe_rshift_func_int64_t_s_u(((l_50[4] && l_73) , l_50[6]), p_18))) ^ p_19) == l_50[4]) , l_50[4]) , &l_46)), (*g_72))) | 0UL)) != 0x6A19L)))), p_22)) >= 0x2CED7563L) , 2L), p_18)) <= l_77) , l_78) && 0L) != g_36[4][0]), (*g_72))) <= l_77), 18446744073709551612UL)) >= l_78))), 0xC39FL))) ^ g_42.f5))) > 0x1197L))) || l_50[2]) || g_23)) && 1UL);
    for (l_73 = 0; (l_73 < (-25)); l_73 = safe_sub_func_uint64_t_u_u(l_73, 8))
    { 
        int32_t **l_89 = (void*)0;
        int32_t *l_91 = &l_83;
        int32_t **l_90 = &l_91;
        (*l_90) = &g_4;
        if (l_78)
            break;
        if ((*p_20))
        { 
            return &g_5;
        }
        else
        { 
            int32_t l_92[10] = {2L,2L,2L,2L,2L,2L,2L,2L,2L,2L};
            int32_t *l_93 = &g_9;
            int i;
            (*p_20) ^= 0xA8A01F12L;
            if (l_92[5])
                continue;
            g_94[2] = l_93;
        }
    }
    (*l_95) = g_42;
    return &g_4;
}



static int64_t  func_26(int64_t  p_27, int32_t * p_28)
{ 
    return p_27;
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
    transparent_crc(g_4, "g_4", print_hash_value);
    transparent_crc(g_5, "g_5", print_hash_value);
    transparent_crc(g_9, "g_9", print_hash_value);
    transparent_crc(g_14, "g_14", print_hash_value);
    transparent_crc(g_23, "g_23", print_hash_value);
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 1; j++)
        {
            transparent_crc(g_36[i][j], "g_36[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_42.f0, "g_42.f0", print_hash_value);
    transparent_crc(g_42.f1, "g_42.f1", print_hash_value);
    transparent_crc(g_42.f2, "g_42.f2", print_hash_value);
    transparent_crc(g_42.f3, "g_42.f3", print_hash_value);
    transparent_crc(g_42.f4, "g_42.f4", print_hash_value);
    transparent_crc(g_42.f5, "g_42.f5", print_hash_value);
    transparent_crc(g_42.f6, "g_42.f6", print_hash_value);
    transparent_crc(g_42.f7, "g_42.f7", print_hash_value);
    transparent_crc(g_42.f8, "g_42.f8", print_hash_value);
    transparent_crc(g_42.f9, "g_42.f9", print_hash_value);
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 4; j++)
        {
            for (k = 0; k < 7; k++)
            {
                transparent_crc(g_52[i][j][k], "g_52[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 4; j++)
        {
            transparent_crc(g_80[i][j], "g_80[i][j]", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_82, "g_82", print_hash_value);
    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 1; j++)
        {
            for (k = 0; k < 8; k++)
            {
                transparent_crc(g_85[i][j][k], "g_85[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    transparent_crc(g_86, "g_86", print_hash_value);
    transparent_crc(g_131.f0, "g_131.f0", print_hash_value);
    transparent_crc(g_131.f1, "g_131.f1", print_hash_value);
    transparent_crc(g_131.f2, "g_131.f2", print_hash_value);
    transparent_crc(g_131.f3, "g_131.f3", print_hash_value);
    transparent_crc(g_131.f4, "g_131.f4", print_hash_value);
    transparent_crc(g_131.f5, "g_131.f5", print_hash_value);
    transparent_crc(g_131.f6, "g_131.f6", print_hash_value);
    transparent_crc(g_131.f7, "g_131.f7", print_hash_value);
    transparent_crc(g_131.f8, "g_131.f8", print_hash_value);
    transparent_crc(g_131.f9, "g_131.f9", print_hash_value);
    transparent_crc(g_132.f0, "g_132.f0", print_hash_value);
    transparent_crc(g_132.f1, "g_132.f1", print_hash_value);
    transparent_crc(g_132.f2, "g_132.f2", print_hash_value);
    transparent_crc(g_132.f3, "g_132.f3", print_hash_value);
    transparent_crc(g_132.f4, "g_132.f4", print_hash_value);
    transparent_crc(g_132.f5, "g_132.f5", print_hash_value);
    transparent_crc(g_132.f6, "g_132.f6", print_hash_value);
    transparent_crc(g_132.f7, "g_132.f7", print_hash_value);
    transparent_crc(g_132.f8, "g_132.f8", print_hash_value);
    transparent_crc(g_132.f9, "g_132.f9", print_hash_value);
    transparent_crc(g_133.f0, "g_133.f0", print_hash_value);
    transparent_crc(g_133.f1, "g_133.f1", print_hash_value);
    transparent_crc(g_133.f2, "g_133.f2", print_hash_value);
    transparent_crc(g_133.f3, "g_133.f3", print_hash_value);
    transparent_crc(g_133.f4, "g_133.f4", print_hash_value);
    transparent_crc(g_133.f5, "g_133.f5", print_hash_value);
    transparent_crc(g_133.f6, "g_133.f6", print_hash_value);
    transparent_crc(g_133.f7, "g_133.f7", print_hash_value);
    transparent_crc(g_133.f8, "g_133.f8", print_hash_value);
    transparent_crc(g_133.f9, "g_133.f9", print_hash_value);
    for (i = 0; i < 2; i++)
    {
        transparent_crc(g_134[i].f0, "g_134[i].f0", print_hash_value);
        transparent_crc(g_134[i].f1, "g_134[i].f1", print_hash_value);
        transparent_crc(g_134[i].f2, "g_134[i].f2", print_hash_value);
        transparent_crc(g_134[i].f3, "g_134[i].f3", print_hash_value);
        transparent_crc(g_134[i].f4, "g_134[i].f4", print_hash_value);
        transparent_crc(g_134[i].f5, "g_134[i].f5", print_hash_value);
        transparent_crc(g_134[i].f6, "g_134[i].f6", print_hash_value);
        transparent_crc(g_134[i].f7, "g_134[i].f7", print_hash_value);
        transparent_crc(g_134[i].f8, "g_134[i].f8", print_hash_value);
        transparent_crc(g_134[i].f9, "g_134[i].f9", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    for (i = 0; i < 5; i++)
    {
        transparent_crc(g_135[i].f0, "g_135[i].f0", print_hash_value);
        transparent_crc(g_135[i].f1, "g_135[i].f1", print_hash_value);
        transparent_crc(g_135[i].f2, "g_135[i].f2", print_hash_value);
        transparent_crc(g_135[i].f3, "g_135[i].f3", print_hash_value);
        transparent_crc(g_135[i].f4, "g_135[i].f4", print_hash_value);
        transparent_crc(g_135[i].f5, "g_135[i].f5", print_hash_value);
        transparent_crc(g_135[i].f6, "g_135[i].f6", print_hash_value);
        transparent_crc(g_135[i].f7, "g_135[i].f7", print_hash_value);
        transparent_crc(g_135[i].f8, "g_135[i].f8", print_hash_value);
        transparent_crc(g_135[i].f9, "g_135[i].f9", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_136.f0, "g_136.f0", print_hash_value);
    transparent_crc(g_136.f1, "g_136.f1", print_hash_value);
    transparent_crc(g_136.f2, "g_136.f2", print_hash_value);
    transparent_crc(g_136.f3, "g_136.f3", print_hash_value);
    transparent_crc(g_136.f4, "g_136.f4", print_hash_value);
    transparent_crc(g_136.f5, "g_136.f5", print_hash_value);
    transparent_crc(g_136.f6, "g_136.f6", print_hash_value);
    transparent_crc(g_136.f7, "g_136.f7", print_hash_value);
    transparent_crc(g_136.f8, "g_136.f8", print_hash_value);
    transparent_crc(g_136.f9, "g_136.f9", print_hash_value);
    for (i = 0; i < 7; i++)
    {
        transparent_crc(g_151[i].f0, "g_151[i].f0", print_hash_value);
        transparent_crc(g_151[i].f1, "g_151[i].f1", print_hash_value);
        transparent_crc(g_151[i].f2, "g_151[i].f2", print_hash_value);
        transparent_crc(g_151[i].f3, "g_151[i].f3", print_hash_value);
        transparent_crc(g_151[i].f4, "g_151[i].f4", print_hash_value);
        transparent_crc(g_151[i].f5, "g_151[i].f5", print_hash_value);
        transparent_crc(g_151[i].f6, "g_151[i].f6", print_hash_value);
        transparent_crc(g_151[i].f7, "g_151[i].f7", print_hash_value);
        transparent_crc(g_151[i].f8, "g_151[i].f8", print_hash_value);
        transparent_crc(g_151[i].f9, "g_151[i].f9", print_hash_value);
        if (print_hash_value) printf("index = [%d]\n", i);

    }
    transparent_crc(g_160, "g_160", print_hash_value);
    for (i = 0; i < 6; i++)
    {
        for (j = 0; j < 9; j++)
        {
            transparent_crc(g_163[i][j].f0, "g_163[i][j].f0", print_hash_value);
            if (print_hash_value) printf("index = [%d][%d]\n", i, j);

        }
    }
    transparent_crc(g_172.f0, "g_172.f0", print_hash_value);
    transparent_crc(g_172.f1, "g_172.f1", print_hash_value);
    transparent_crc(g_172.f2, "g_172.f2", print_hash_value);
    transparent_crc(g_172.f3, "g_172.f3", print_hash_value);
    transparent_crc(g_172.f4, "g_172.f4", print_hash_value);
    transparent_crc(g_172.f5, "g_172.f5", print_hash_value);
    transparent_crc(g_172.f6, "g_172.f6", print_hash_value);
    transparent_crc(g_172.f7, "g_172.f7", print_hash_value);
    transparent_crc(g_172.f8, "g_172.f8", print_hash_value);
    transparent_crc(g_172.f9, "g_172.f9", print_hash_value);
    transparent_crc(g_182.f0, "g_182.f0", print_hash_value);
    transparent_crc(g_182.f1, "g_182.f1", print_hash_value);
    transparent_crc(g_182.f2, "g_182.f2", print_hash_value);
    transparent_crc(g_182.f3, "g_182.f3", print_hash_value);
    transparent_crc(g_182.f4, "g_182.f4", print_hash_value);
    transparent_crc(g_182.f5, "g_182.f5", print_hash_value);
    transparent_crc(g_182.f6, "g_182.f6", print_hash_value);
    transparent_crc(g_182.f7, "g_182.f7", print_hash_value);
    transparent_crc(g_182.f8, "g_182.f8", print_hash_value);
    transparent_crc(g_182.f9, "g_182.f9", print_hash_value);
    transparent_crc(g_187, "g_187", print_hash_value);
    transparent_crc(g_207, "g_207", print_hash_value);
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 8; j++)
        {
            for (k = 0; k < 3; k++)
            {
                transparent_crc(g_209[i][j][k], "g_209[i][j][k]", print_hash_value);
                if (print_hash_value) printf("index = [%d][%d][%d]\n", i, j, k);

            }
        }
    }
    platform_main_end(crc32_context ^ 0xFFFFFFFFUL, print_hash_value);
    return 0;
}
