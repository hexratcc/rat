// expect: 204
// Brace-less strings fill the rows of a 3D char array and a 3D pointer array.
char g[2][2][3] = { "ab", "cd", "ef" };
const char* t[2][2][2] = { "a", "b", "c" };
int main(void) {
	char l[2][2][3] = { "ab", "cd", "ef" };
	return g[1][0][0] + l[1][0][1] + t[0][1][0][0] - 'c' + (g[1][1][0] == 0);
}
