// expect: 0
// a VLA bound in a cast or compound literal type is evaluated once
int i;
void *p;

int main(void) {
	char buf[8];
	(int (*)[++i])p;
	(void)(int (*)[++i]){p};
	if(i != 2)
		return 1;
	if(sizeof(*(char (*)[++i])buf) != 3 || i != 3)
		return 2;
	for(int c = 0; c < 2; ++c) {
		i = 4;
		unsigned long size = sizeof(*(c ? (char (*)[i++])buf : (char (*)[i++])buf));
		if(i != 5 || (c && size != 4))
			return 3;
	}
	int n = 3, *np = &n;
	char (*q)[n] = (char (*)[n])buf;
	if(p)
		q = i ? q : (char (*)[*np])buf;
	if(sizeof *q != 3)
		return 4;
	if(sizeof *(p ? (char (*)[n])buf : (char (*)[3])buf) != 3)
		return 5;
	i = 0;
	(void)(p ? (char (*)[i++])buf : 0);
	if(i != 0)
		return 6;
	return 0;
}
