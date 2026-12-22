// expect: 2
int main() {
    short data[5] = {1, 2, 3, 4, 5};
    short *start = data + 1;
    short *end = data + 3;
    return end - start;
}
