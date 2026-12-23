// expect: 7
int main() {
    char buffer[100];
    char *p1 = buffer;
    char *p2 = buffer + 7;
    return p2 - p1;  /* Should return 7 */
}
