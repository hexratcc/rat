// expect: 0
int main(void) {
    typedef int *values_t[2];
    typedef values_t restrict restricted_values_t;
    int value = 7;
    restricted_values_t values = {&value, 0};
    return *values[0] != 7;
}
