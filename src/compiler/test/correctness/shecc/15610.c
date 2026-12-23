// expect: 0
int main() {
    char buffer[100];
    char *p1 = buffer + 25;
    char *p2 = buffer + 25;
    return p2 - p1;  /* Same position = 0 */
}
