// expect: 5
int main() {
    char data[50];
    char *high = data + 10;
    char *low = data + 5;
    return high - low;  /* Should return 5 */
}
