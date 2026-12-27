// expect: 0
// passes: inline
// the only return of spin is dead, so the division must stay below its branch

int calls, zero;
static int spin(int step) {
top:
	calls += step;
	goto top;
again:
	if(step) goto again;
	return step;
}
int quotient(int a, int b) {
	int result = a;
	if(b) {
		int divided = a / b;
		result = spin(divided) + divided;
	}
	return result;
}
int main(void) { return quotient(calls, zero); }
