// expect: 41
#include <stdio.h>
#include <string.h>
int main()
{
    char buf[16];
    int n = 0;
    int *pn = &n;
    n = 3;
    sprintf(buf, "%d", *pn);
    n = strlen(buf) + 40;
    return *pn;
}
