// expect: 0
// either global may be defined after its first declaration
int *g;
int e = 1;
int *g = &e;

extern int *p;
int x = 2;
int *p = &x;

extern const int *const tab[];
static const int info = 3;
const int *const tab[] = {&info};

extern int later;
int *q = &later;
int later = 4;

int main(void) {
	return *g + *p + *tab[0] + *q - 10;
}
