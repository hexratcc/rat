// expect: 7
typedef int *int_ptr;
typedef char *char_ptr;
int main() {
    int x = 7;
    char c = 'A';
    int_ptr ip = &x;
    char_ptr cp = &c;
    return *ip;  /* Different typedef pointer types - WORKING */
}
