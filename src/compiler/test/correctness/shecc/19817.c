// expect: 0
int half_target = 9;
struct half_record { int pad[100]; short h1; short h2; int *link; };
struct half_record half_global = { .h1 = 1, .h2 = 2, .link = &half_target };
int main(void) {
    return half_global.h1 != 1 || half_global.h2 != 2 ||
           *half_global.link != 9;
}
