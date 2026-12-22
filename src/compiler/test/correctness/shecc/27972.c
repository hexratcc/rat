// expect: 142
struct character {
    char first;
    char second;
};

int main() {
    struct character ch;
    ch.first = 'A';
    ch.second = 'M';
    return ch.first + ch.second;  /* 65 + 77 = 142 */
}
