// expect: 5
union flags { unsigned int value : 3; unsigned int raw; };
int main(void) { union flags value = {0}; value.value = 5; return value.value; }
