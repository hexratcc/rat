// expect: 0
struct s { char bytes[2147483644]; int tail[]; };
int main(void) { return sizeof(struct s) == 2147483644 ? 0 : 1; }
