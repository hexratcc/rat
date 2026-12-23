// expect: 0
typedef int (*row_pointer)[3];
int row[3] = {1, 2, 3};
int plane[2][3] = {{1, 2, 3}, {4, 5, 6}};
char *strings[2] = {"ab", "cd"};
struct S {
    int (*row)[3];
    row_pointer alias;
    int (*plane)[2][3];
    char *(*strings)[2];
    int (**slot)[3];
};
int main(void) {
    struct S s;
    struct S *ps = &s;
    int *first;
    s.row = &row;
    s.alias = &row;
    s.plane = &plane;
    s.strings = &strings;
    s.slot = &s.row;
    first = *s.row;
    (*s.row)[0] = 7;
    return (*s.row)[1] != 2 || (*ps->row)[2] != 3 || first[1] != 2 ||
           (*s.alias)[0] != 7 || (*ps->plane)[1][2] != 6 ||
           (*s.strings)[1][1] != 'd' || sizeof(*s.row) != 3 * sizeof(int) ||
           (**s.slot)[2] != 3 || row[0] != 7;
}
