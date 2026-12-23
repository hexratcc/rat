// expect: 3
int callback(void) { return 7; }
_Bool returns_callback(void) { return callback; }
int main(void) {
    _Bool initialized = callback;
    _Bool assigned = 0;
    assigned = callback;
    return initialized + assigned + returns_callback();
}
