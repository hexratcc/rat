// goto into the scope of a VLA, 6.8.6.1p1
int main(int argc, char** argv) {
	(void)argv;
	goto in;
	{
		int a[argc + 1];
	in:
		a[0] = 0;
		return a[0];
	}
}
