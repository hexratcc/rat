// expect: 100
int main() {
    int x = 100;
    char c = (char)x;
    int y = (int)c;
    return y;  /* Returns 100 */
}
