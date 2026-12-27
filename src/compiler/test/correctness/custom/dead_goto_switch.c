// expect: 0
// a loop before the first case, that nothing enters

int main(void) {
	int k = 0;
	switch(k) {
	again:
		k = k + 1;
		if(k) goto again;
	case 0: return 0;
	}
	return 1;
}
