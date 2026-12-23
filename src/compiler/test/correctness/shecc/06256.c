// expect: 0
typedef int row[3];
typedef int (*row_pointer)[3];
typedef int *(*slot_row_pointer)[3];
typedef char *str;
int x = 9;
row r = {4, 5, 6};
int *slots[3] = {&x, 0, 0};
str strings[3] = {"ab", "cd", "ef"};
int main(void) {
    row *g2 = &r;
    row_pointer t = &r;
    row_pointer *tt = &t;
    int (**direct)[3] = &t;
    slot_row_pointer u = &slots;
    slot_row_pointer *uu = &u;
    str (*p)[3] = &strings;
    p[0][2] = "gh";
    return (*g2)[2] != 6 || (*tt)[0][1] != 5 || (*direct)[0][2] != 6 ||
           sizeof(**tt) != 3 * sizeof(int) || **uu != slots ||
           ***uu != &x || ****uu != 9 || sizeof(*p) != 3 * sizeof(str) ||
           sizeof(p[0][1]) != sizeof(str) || p[0][1][1] != 'd' ||
           strings[2][1] != 'h';
}
