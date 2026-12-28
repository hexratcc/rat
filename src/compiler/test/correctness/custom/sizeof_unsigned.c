// expect: 1
// sizeof yields size_t (unsigned), compared here against a small signed constant.
int main(void) {
	return sizeof(int) > 0;
}
