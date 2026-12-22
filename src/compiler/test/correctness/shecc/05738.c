// expect: 2
struct unsigned_members { unsigned char byte; unsigned short half; };
int main(void) {
    struct unsigned_members value = {255, 65535};
    return (value.byte / 2 == 127) + (value.half / 2 == 32767);
}
