// expect: 7
struct values { int first; int second; int third; };
int main(void) {
    struct values value = (struct values){.third = 5, .second = 2};
    return value.first + value.second + value.third;
}
