// expect: -106
int main() {
    int x = 150;
    char c;
    c = (char)x;
    return (int)c;  /* Returns 150 */
}
