// expect: 0
#include <ctype.h>
#include <time.h>
int main(void)
{
    time_t t = 951782400; /* 2000-02-29 00:00:00 UTC */
    struct tm *g = gmtime(&t);
    int r = 0;
    if (g->tm_year != 100 || g->tm_mon != 1 || g->tm_mday != 29 || g->tm_wday != 2 || g->tm_yday != 59) r |= 1;
    struct tm b = *g;
    time_t t0 = mktime(&b); /* local time zone in a dynamic build */
    b.tm_mday += 1;
    struct tm c;
    c.tm_sec = 0;
    c.tm_min = 0;
    c.tm_isdst = 0;
    c.tm_mon = 0;
    c.tm_year = 100;
    c.tm_mday = 32; /* noon, so a zone offset cannot move the date */
    c.tm_hour = 12;
    time_t t1 = mktime(&b);
    time_t t2 = mktime(&c);
    if (t1 - t0 != 86400 || t2 == -1 || c.tm_mon != 1 || c.tm_mday != 1) r |= 2;
    if (time(0) < 1700000000) r |= 4;
    if (clock() < 0) r |= 8;
    if (!isspace('\n') || !isupper('A') || tolower('A') != 'a' || ispunct('a') || !ispunct('!') ) r |= 64;
    return r;
}
