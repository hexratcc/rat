// expect: 0
int (**slot)(int) = 0;
int main(void) { return slot != 0; }
