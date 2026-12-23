// expect: 0
int main() {
    int x = 0;
    char c = (char)x;
    return (int)c;  /* Returns 0 */
}
