// expect: 0
// skip-target: windows

#include <limits.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>

int main(void) {
	const char* name = setlocale(LC_ALL, "C");
	if (!name || strcmp(name, "C") != 0)
		return 1;
	if (!setlocale(LC_NUMERIC, NULL) || !setlocale(LC_COLLATE, NULL))
		return 2;
	if (sizeof(struct lconv) != 96) // glibc size
		return 3;
	struct lconv* conv = localeconv();
	if (strcmp(conv->decimal_point, ".") != 0 || strcmp(conv->negative_sign, "") != 0)
		return 4;
	if (conv->n_sign_posn != CHAR_MAX || conv->int_n_sign_posn != CHAR_MAX)
		return 5;
	int (*collate)(const char*, const char*) = strcoll;
	char* (*makeName)(char*) = tmpnam;
	if (collate("a", "b") >= 0 || collate("b", "b") != 0)
		return 6;
	char path[L_tmpnam];
	if (makeName(path) != path || path[0] != '/')
		return 7;
	return 0;
}
