// expect: 0
#define VALUE "ab\"c"

int
main(void)
{
	const char *value = VALUE;

	return 0;
}
