// expect: 0
#include <string.h>

int
main()
{
	char *p;
	
	p = "hello";
	return strlen(p) - 5;
}
