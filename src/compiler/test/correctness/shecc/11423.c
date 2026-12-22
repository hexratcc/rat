// expect: 1
int named_for_func(void) { return __func__[0] == 'n'; }
int main(void) { return named_for_func(); }
