// expect: 0
int main(void)
{
    int *row = (int[2][3]){{1, 2, 3}, {4, 5, 6}}[1];

    if (sizeof((int[2][3]){{1}}[1]) != 3 * sizeof(int) ||
        sizeof((int[2][2][3]){{{1}}}[1]) != 6 * sizeof(int))
        return 1;
    if (sizeof((int[2][3]){{1}}[1][2]) != sizeof(int) ||
        sizeof((int[2][3]){{1}}) != 6 * sizeof(int))
        return 2;
    if (row[2] != 6 || *(int[2][3]){{1, 2, 3}, {4, 5, 6}}[1] != 4 ||
        (int[2][3]){{1, 2, 3}, {4, 5, 6}}[1][2] != 6)
        return 3;
    return 0;
}
