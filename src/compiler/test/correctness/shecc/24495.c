// expect: 9
#define TARGET target
int target(void) { return 9; }
int main(void) { return TARGET(); }
