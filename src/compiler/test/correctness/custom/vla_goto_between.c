// expect: 0
// A goto out of an inner VLA scope frees the VLAs after its label, not those before it.

int inBlock(int n) {
	int i = 0;
	int a[n];
	a[0] = 7;
again:;
	int b[n];
	{
		int c[n];
		b[0] = c[0] = i;
		if(i++ < 100000) goto again;
	}
	return a[0];
}

int inStmtExpr(int n) {
	int i = 0;
	({
	again:;
		int b[n];
		b[0] = i;
		if(i++ < 100000) goto again;
	});
	return i;
}

int main(void) { return inBlock(1000) != 7 || inStmtExpr(1000) != 100001; }
