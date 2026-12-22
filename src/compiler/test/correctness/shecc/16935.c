// expect: 0
typedef int row[2];
int m[3][2], m3[4][2][3];
#define OFF(p, base) ((char *) (p) - (char *) (base))
int main(void) {
    row *p = &m[0];
    int (*q)[2][3] = &m3[0];
    int i = 1;
    p[1][1] = 5;
    if (OFF(&p[1], m) != sizeof(row) || OFF(&p[i], m) != sizeof(row) ||
        OFF(&p[i] + 1, m) != 2 * sizeof(row) || (*&p[i])[1] != 5)
        return 1;
    if (sizeof(p[0]) != sizeof(row) || sizeof(*p) != sizeof(row) ||
        sizeof p[0][1] != sizeof(int) || OFF(p + 1, p) != sizeof(row))
        return 2;
    if (OFF(&q[i], m3) != sizeof m3[0] || OFF(&q[1][1], m3) != 36 ||
        OFF(&q[i][1] + 1, m3) != 48 || OFF(&q[1][1][2], m3) != 44)
        return 3;
    return 0;
}
