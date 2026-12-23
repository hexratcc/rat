// expect: 65
int main() {
    char letters[3][3];

    /* Store letters A-I in 3x3 grid */
    letters[0][0] = 'A';  /* 65 */
    letters[0][1] = 'B';
    letters[0][2] = 'C';
    letters[1][0] = 'D';
    letters[1][1] = 'E';
    letters[1][2] = 'F';
    letters[2][0] = 'G';
    letters[2][1] = 'H';
    letters[2][2] = 'I';

    /* Return the first letter */
    return letters[0][0];
}
