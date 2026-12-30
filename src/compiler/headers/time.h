#ifndef _RATCC_TIME_H
#define _RATCC_TIME_H

#define __NEED_size_t
#define __NEED_time_t
#define __NEED_clock_t
#include <bits/alltypes.h>

#define NULL ((void*)0)

#define CLOCKS_PER_SEC 1000000L

struct tm {
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	int tm_year;
	int tm_wday;
	int tm_yday;
	int tm_isdst;
	/* glibc layout */
	long tm_gmtoff;
	const char* tm_zone;
};

time_t time(time_t* out);
double difftime(time_t end, time_t start);
struct tm* gmtime(const time_t* t);
struct tm* localtime(const time_t* t);
time_t mktime(struct tm* tm);
clock_t clock(void);
size_t strftime(char* buf, size_t size, const char* fmt, const struct tm* tm);

#endif
