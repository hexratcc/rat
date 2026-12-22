// expect: 5
enum typed_char_values { first = 'a' << 1U, second = ('x' << 2) + 0U,
                         third = 'b' >> 1U, fourth = -'c' >> 1U };
int main(void) {
    int hit = 0;
    switch (194) {
    case 'a' << 1U:
        hit = 1;
    }
    return (first == 194) + (second == 480) + (third == 49) +
           (fourth == -50) + hit;
}
