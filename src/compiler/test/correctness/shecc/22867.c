// expect: 12
enum { shift_base = 1 << 30 };
int shift_bound[(shift_base >> 29) + (3 >> 1)];
int shift_global = -8 >> 1;
int main(void)
{
    switch (4) {
    case 16 >> 2:
        return sizeof(shift_bound) / sizeof(int) + shift_global + 13;
    }
    return 0;
}
