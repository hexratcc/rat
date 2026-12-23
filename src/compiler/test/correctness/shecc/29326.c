// expect: 3
struct flags { _Bool file : 1; _Bool local : 1; };
static struct flags file_flags = {2, 0};
int main(void) {
    struct flags local = {0};
    local.local = 2;
    return file_flags.file + file_flags.local + local.file + local.local +
           (sizeof(struct flags) == 1 ? 1 : 0);
}
