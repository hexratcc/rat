// expect: 0
struct values { int code; };
struct values global_values = {L'\u00e9'};
int main(void) { return global_values.code != 0xe9; }
