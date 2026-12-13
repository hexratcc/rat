// a case label in the scope of a VLA the switch is outside of, 6.8.4.2p2
int main(int argc, char** argv) {
	(void)argv;
	switch(argc) {
		int a[argc + 1];
	default:
		a[0] = 0;
		return a[0];
	}
}
