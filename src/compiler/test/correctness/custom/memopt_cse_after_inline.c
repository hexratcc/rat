// expect: 0
// passes: gvn memoryopt inline

// inlining clones the load of G in get() into main. The clone comes first in the memory chain
// but has a higher node id than main's own load of G
struct R {
	long a, b;
};

static struct R G = {1, 2};

static struct R get(void) { return G; }

int main(void) {
	struct R r = get();
	if(r.a != G.a || r.b != G.b)
		return 1;
	return 0;
}
