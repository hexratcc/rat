// expect: 0
int global_values[] = {L'\u00e9'};
int main(void) { return global_values[0] != 0xe9; }
