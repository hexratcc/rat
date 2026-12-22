// expect: -56
int main() {
    int x = 200;
    return (int)((char)((int)x));  /* Returns 200 */
}
