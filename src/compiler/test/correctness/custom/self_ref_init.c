// expect: 0
// an object is in scope in its own initializer
struct node {
	int v;
	struct node *next;
};

struct mnode {
	char *p;
	char m[4];
	struct mnode *self;
};

struct node g = {1, &g};
void *gp = &gp;
struct mnode ga[2] = {{0, "", 0}, {ga[1].m, "", &ga[0]}};

int main(void) {
	struct node n = {2, &n};
	struct node a[2] = {{3, &a[1]}, {4, &a[0]}};
	static struct node s = {5, &s};
	static struct node sa[2] = {{6, &sa[1]}, {7, &sa[0]}};
	static void *sp = &sp;
	_Complex double *zp;
	_Complex double z = (zp = &z) != 0;
	if(g.next != &g || gp != &gp)
		return 1;
	if(n.next != &n || a[0].next != &a[1] || a[1].next->v != 3)
		return 2;
	if(s.next != &s || sp != &sp || sa[0].next != &sa[1] || sa[1].next->v != 6)
		return 3;
	if(zp != &z || z != 1)
		return 4;
	if(ga[1].p != ga[1].m || ga[1].self != ga)
		return 5;
	return 0;
}
