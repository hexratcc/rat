// expect: 0
// passes:
// a load in a loop that nothing enters

int k;
int main(void) {
	return 0;
again:
	k = k + 1;
	if(k) goto again;
	return 1;
}
