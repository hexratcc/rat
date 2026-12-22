// expect: 0
unsigned int a = 1;
unsigned int b = 2;
signed char c = 3;
unsigned short d = 4;
int e = 7;
unsigned long long wide = 0x678d2f31;
void set(unsigned int v) { a = v; c = -1; d = 65535; }
int main(void) {
    set(0xffffffff);
    return b != 2 || e != 7 || c != -1 || d != 65535 || a != 0xffffffff ||
           (b >> (wide & 31)) != 0 || (a >> (wide & 31)) != 0x7fff;
}
