// expect: 0
typedef int (*callback_t)(int);
typedef callback_t callback_alias_t;
int plus1(int value) { return value + 1; }
int invoke(callback_alias_t callback) { return callback(4) - 5; }
int main(void) {
    callback_t callback = plus1;
    return invoke(callback) || sizeof(callback_t) != sizeof(void *);
}
