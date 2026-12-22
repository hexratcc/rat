// expect: 8
int main() {
    return '\10';   /* Should return 8 (octal 10 = backspace) */
}
