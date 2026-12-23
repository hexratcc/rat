// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
callback_t global_callback = plus1;
int invoke(callback_t callback) { return callback(4); }
int main(void) {
    callback_t local_callback = global_callback;
    return invoke(local_callback) != 5;
}
