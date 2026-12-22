// expect: 0
char trailing[] = "\\";
int main(void) {
    char *pair = "a\\\\" "b\\";
    const char *quote = "\\\"";
    return (sizeof trailing != 2 || trailing[0] != '\\') +
           (pair[1] != '\\' || pair[2] != '\\' || pair[3] != 'b' ||
            pair[4] != '\\' || pair[5] != 0) *
               2 +
           (quote[0] != '\\' || quote[1] != '"' || quote[2] != 0) * 4;
}
