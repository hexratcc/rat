// expect: 0
typedef int (*callback_t)(int);
typedef struct { callback_t callback; } holder_t;
int plus1(int value) { return value + 1; }
int main(void) {
    holder_t holder = {plus1};
    return holder.callback(4) != 5;
}
