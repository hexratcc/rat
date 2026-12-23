// expect: 9
// passes: verify
// loops that nothing enters

volatile int v;

int loop_only(void) {
	int x = 3;
	goto out;
a:
	x++;
	goto b;
b:
	goto a;
out:
	return x;
}

int header_only(void) {
	int x = 3;
	goto out;
	{
		while(x < 10)
			x++;
	a:;
	}
out:
	return x;
}

int into_live(void) {
	int x = 3;
	goto out;
a:
	v = x;
	x = 5;
	if(v)
		goto a;
out:
	return x;
}

int main(void) { return loop_only() + header_only() + into_live(); }
