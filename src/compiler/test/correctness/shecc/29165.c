// expect: 0
typedef _Bool bool_alias;
struct flags { bool_alias value : 1; };
int main(void) {
    struct flags value = {2};
    value.value = 3;
    return value.value != 1 || sizeof(struct flags) != 1;
}
