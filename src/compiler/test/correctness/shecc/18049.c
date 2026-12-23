// expect: 17
extern int external_value;
extern int external_function(void);
int external_value = 10;
int external_function(void) { return 7; }
int main(void) { return external_value + external_function(); }
