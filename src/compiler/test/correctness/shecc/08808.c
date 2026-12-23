// expect: 120
int main(void) {
    typedef int row_t[2];
    typedef row_t plane_t[3];
    typedef plane_t cube_t[2];
    typedef cube_t hyper_t[2];
    typedef hyper_t hyper_alias_t;
    hyper_alias_t values = {0};
    values[1][1][2][1] = 24;
    return sizeof(hyper_alias_t) + values[1][1][2][1];
}
