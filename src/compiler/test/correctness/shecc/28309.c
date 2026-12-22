// expect: 7
int callback(void) { return 7; }
int main(void) { return (*callback)(); }
