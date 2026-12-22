// expect: 5
typedef int (*nullable_selector_t)(int);
int nullable_increment(int value) { return value + 1; }
int main(void)
{
    nullable_selector_t callback = 1 ? nullable_increment : 0;
    return callback ? callback(4) : 0;
}
