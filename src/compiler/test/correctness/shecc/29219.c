// expect: 3701
struct flags {
    unsigned int low : 3;
    unsigned int : 2;
    unsigned int high : 3;
};
static struct flags file_flags = {5, 6};
int main(void) {
    struct flags local = {1, 7};
    return file_flags.low + file_flags.high * 8 +
           local.low * 64 + local.high * 512;
}
