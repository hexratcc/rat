// expect: 10
int main() {
    char text[50];
    char *start = text;
    char *end = text + 10;
    return end - start;
}
