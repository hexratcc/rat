// expect: 0
typedef int (*call_t)(int, long long);
typedef int (*thunk_t)(void);
int words(int a, int skipped, int low, int high) { return low + high; }
int one(int x) { return x; }
int main(void) {
    call_t call = (call_t) words;
    int (*thunk)(void) = (thunk_t) one;
    thunk_t again = (thunk_t) one;
    return call != (call_t) words || thunk != again;
}
