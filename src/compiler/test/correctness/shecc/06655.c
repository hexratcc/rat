// expect: 0
int fold_add(int a, int b) { int r = a + b; int s = a + b; return r + s; }
int fold_sub(int a, int b) { int r = a - b; int s = a - b; return r + s; }
int fold_mul(int a, int b) { int r = a * b; int s = a * b; return r + s; }
int fold_div(int a, int b) { int r = a / b; int s = a / b; return r + s; }
int fold_mod(int a, int b) { int r = a % b; int s = a % b; return r + s; }
int fold_and(int a, int b) { int r = a & b; int s = a & b; return r + s; }
int fold_or(int a, int b) { int r = a | b; int s = a | b; return r + s; }
int fold_xor(int a, int b) { int r = a ^ b; int s = a ^ b; return r + s; }
int fold_shl(int a, int b) { int r = a << b; int s = a << b; return r + s; }
int fold_shr(int a, int b) { int r = a >> b; int s = a >> b; return r + s; }
int main()
{
    int bad = 0;
    if (fold_add(29, 3) != 64)
        bad |= 1;
    if (fold_sub(29, 3) != 52)
        bad |= 2;
    if (fold_mul(29, 3) != 174)
        bad |= 4;
    if (fold_div(29, 3) != 18)
        bad |= 8;
    if (fold_mod(29, 3) != 4)
        bad |= 16;
    if (fold_and(29, 3) != 2)
        bad |= 32;
    if (fold_or(29, 3) != 62)
        bad |= 64;
    if (fold_xor(29, 3) != 60)
        bad |= 128;
    if (fold_shl(29, 3) != 464)
        bad |= 256;
    if (fold_shr(29, 3) != 6)
        bad |= 512;
    return bad != 0;
}
