// expect: 0
typedef int matrix[2][3];
int m[2][3];
int space[2][2][3];
char *names[2][2] = {{"a", "b"}, {"c", "d"}};
typedef int *slots[2][2];
int k0 = 5, k1 = 6;
slots pointers = {{&k0, &k1}, {&k1, &k0}};
struct holder { int (*direct)[2][3]; matrix *named; } holder = {&m, &m};
int main(void)
{
    matrix *p = &m;
    int (*q)[2][3] = &m;
    int (*deep)[2][2][3] = &space;
    char *(*words)[2][2] = &names;
    slots *slot = &pointers;
    int (*row_slots[2])[2][3] = {&m, &m};
    int (**indirect)[2][3] = &row_slots[1];
    struct holder *hp = &holder;
    int *row;

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            m[i][j] = i * 10 + j;
    space[1][1][2] = 7;
    if (p[0][1] != m[1] || q[0][1] != m[1] || p[0][1][2] != 12)
        return 1;
    row = p[0][1];
    if (row[0] != 10 || p[0][1] - p[0][0] != 3 || *(p[0][1] + 1) != 11)
        return 2;
    if (deep[0][1][1] != space[1][1] || deep[0][1][1][2] != 7 ||
        &p[0][1][2] != &m[1][2])
        return 3;
    if (words[0][1] != names[1] || words[0][1][0][0] != 'c' || *words[0][1][1] != 'd')
        return 4;
    if (slot[0][1] != pointers[1] || *slot[0][1][1] != 5)
        return 5;
    if (holder.direct[0][1] != m[1] || hp->named[0][1] != m[1] ||
        holder.direct[0][1][2] != 12)
        return 6;
    if (row_slots[1][0][1] != m[1] || indirect[0][0][1] != m[1] ||
        indirect[0][0][1][2] != 12)
        return 7;
    p[0][1][2] = 55;
    p[0][1][1]++;
    if (m[1][2] != 55 || m[1][1] != 12)
        return 8;
    return 0;
}
