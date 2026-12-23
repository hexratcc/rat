// expect: 0
// a definition without a bound takes the bound of an earlier declaration
extern int a[10];
int a[] = {1, 2};
extern char s[8];
char s[] = "ab";

int main(void) {
	if(sizeof a != 10 * sizeof(int) || sizeof s != 8)
		return 1;
	return a[1] + a[9] + s[7] - 2;
}
