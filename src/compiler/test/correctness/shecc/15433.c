// expect: 0
/* An array operand of a pointer difference decays to a pointer to its first
 * element, a row for a deeper array. The difference is a complete operand of
 * a following + or -, so end - start + 1 counts both ends.
 */
int main(void) {
    char buf[4], *bp = buf + 2, *start = buf;
    int values[5], *ip = values + 3, *first = values;
    int m[3][2], k[2][3][4], (*row)[2] = m + 1;
    if (bp - buf != 2 || buf - bp != -2 || &buf[3] - buf != 3) return 1;
    if (ip - values != 3 || values - ip + 5 != 2 || buf + 3 - buf != 3) return 2;
    if (m[2] - m[0] != 4 || (m + 2) - m != 2 || row - m != 1) return 3;
    if ((k + 1) - k != 1 || &m[2][1] - m[0] != 5) return 4;
    if (bp - start + 1 != 3 || ip - first + 1 + 2 != 6) return 5;
    return 10 - (ip - first) + 1 != 8;
}
