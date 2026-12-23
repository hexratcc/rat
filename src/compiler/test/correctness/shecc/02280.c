// expect: 0
int global_size = sizeof(L'\u00e9');
int main(void) { return global_size != sizeof(int); }
