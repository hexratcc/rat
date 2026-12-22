// expect: 1
struct packet { int value; char data[]; };
union holder { struct packet packet; int value; };
int main(void) { return sizeof(union holder) == sizeof(int); }
