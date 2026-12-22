// expect: 0
char *g;
int main(void) {
    char *s = "a";
    char *t;
    s = "xy";
    t = g = "pq";
    for (s = "zz"; 0;)
        ;
    return s[1] != 'z' || g[1] != 'q' || t[0] != 'p';
}
