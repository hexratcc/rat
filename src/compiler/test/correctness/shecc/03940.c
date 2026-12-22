// expect: 12
short int file_short = 3;
static int short file_static = 1;
typedef unsigned short int file_ushort;
short int keep_short(int long value) { return value; }
struct mixed { short int s; int short unsigned u; long int l; };
int main(void) {
    short int y = 1;
    int short w = -2;
    signed short int s = -1;
    short int signed t = -1;
    unsigned short int u = 65535;
    int long unsigned lu = 5;
    long long int ll = 1;
    long int long il = 2;
    int long long li = 3;
    short volatile unsigned int vu = 65535;
    const int short cs = 4;
    typedef short int block_short;
    block_short b = 7;
    struct mixed m;
    short int pair, *pp = &pair;
    *pp = 1;
    m.u = 65535;
    for (short int i = 0; i < 2; i++)
        y += i;
    return (sizeof(y) == 2) + (w == -2 && s == -1 && t == -1) +
           (u == 65535 && vu == 65535 && m.u == 65535) +
           (sizeof(file_ushort) == 2) + (sizeof(short int) == 2) +
           (sizeof(int long long) == 8) + ((short int) 65539 == 3) +
           (keep_short(file_short + file_static) == 4) +
           (ll + il + li == 6 && lu == 5) + (cs == 4 && b == 7) +
           (sizeof(b) == 2 && sizeof(m.s) == 2) + (y == 2 && pair == 1);
}
