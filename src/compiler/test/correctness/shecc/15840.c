// expect: 253
int main() {
    char data[20];
    char *high = data + 5;
    char *low = data + 8;
    int diff = high - low;  /* -3 */
    /* Convert negative to positive for exit code */
    return diff < 0 ? 256 + diff : diff;  /* Returns 253 (256-3) */
}
