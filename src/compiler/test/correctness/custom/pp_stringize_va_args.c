// expect: 0
// #__VA_ARGS__ keeps the space before a comma
#include <string.h>
#define S(...) #__VA_ARGS__

int main(void) { return strcmp(S( p ,  q , r ), "p , q , r"); }
