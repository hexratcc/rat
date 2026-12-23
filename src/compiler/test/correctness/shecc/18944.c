// expect: 3
#define STRING_LEFT "ab"
#define STRING_RIGHT "cd"
int main(void) {
    char *text = STRING_LEFT STRING_RIGHT;
    return (text[0] == 'a') + (text[2] == 'c') + (text[4] == 0);
}
