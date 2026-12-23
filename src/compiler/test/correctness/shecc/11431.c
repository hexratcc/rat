// expect: 1
int addressed_func_name(void) { return *(*(&__func__)) == 'a'; }
int main(void) { return addressed_func_name(); }
