// expect: 7
struct flags { unsigned int value : 3; };
int main(void) { return (struct flags){7}.value++; }
