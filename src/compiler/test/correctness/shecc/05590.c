// expect: 5
/* C99 integer promotions preserve the magnitude of narrow unsigned values:
 * unary operators promote to int, and the promoted operands then participate
 * in ordinary binary arithmetic.  Sign-extending either source would make
 * these comparisons false. */
int main(void) {
    unsigned char byte = 255;
    unsigned short half = 65535;
    return (+byte == 255) + (~byte == -256) + (-byte == -255) +
           (+half == 65535) + (~half == -65536);
}
