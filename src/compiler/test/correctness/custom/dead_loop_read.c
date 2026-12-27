// expect: 0
// argc is first read after a loop that nothing enters

int main(int argc, char** argv) {
	return 0;
	{
		while(1) {}
		argc++;
	unused:;
	}
}
