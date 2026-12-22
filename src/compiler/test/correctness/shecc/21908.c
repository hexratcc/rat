// expect: 4
struct layout {
    char tag;
    int value;
    short tail;
};
int main(void) {
    struct layout value;
    struct layout values[2];
    return (sizeof(value) == 12) +
           ((char *)&value.value - (char *)&value == 4) +
           ((char *)&value.tail - (char *)&value == 8) +
           ((char *)&values[1] - (char *)&values[0] == 12);
}
