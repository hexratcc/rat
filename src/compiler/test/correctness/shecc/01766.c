// expect: 0
struct item { int values[3]; };
struct outer { struct item member; };
struct outer value = {
    .member.values[2] = 7,
    .member.values[0] = 3,
};
int main(void) {
    return value.member.values[0] != 3 || value.member.values[1] != 0 ||
           value.member.values[2] != 7;
}
