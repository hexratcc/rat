// expect: 0
struct unsigned_members { unsigned char byte; unsigned short half; };
char table[60000];
int main(void) {
    struct unsigned_members value = {200, 50000};
    struct unsigned_members *p = &value;
    unsigned char bytes[1] = {200};
    table[200] = 7;
    table[50000] = 9;
    return table[p->byte] != 7 || table[p->half] != 9 ||
           table[bytes[0]] != 7 || *(table + p->byte) != 7;
}
