// expect: 1
// identical string literals share one module global, so they compare equal by address. Distinct
// contents have distinct storage. C leaves literal identity unspecified, ratcc guarantees this
// per module.
int main(void) {
	const char *a = "interned";
	const char *b = "interned";
	const char *c = "different";
	if (a != b)
		return 0;
	if (a == c)
		return 0;
	if (a[0] != 'i' || c[0] != 'd')
		return 0;
	return 1;
}
