// expect: 98
typedef char *char_ptr;
int main() {
    char chars[5] = {'a', 'b', 'c', 'd', 'e'};
    char_ptr p = chars;
    p = p + 1;  /* Move forward by 1 byte */
    return *p;  /* Should return 'b' = 98 */
}
