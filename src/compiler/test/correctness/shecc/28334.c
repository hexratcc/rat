// expect: 0
struct pair { int left; int right; };
void use(void) { struct pair (*callback)(void); }
int main(void) { use(); return 0; }
