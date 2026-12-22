// expect: 0
typedef int (*row_pointer)[2];
typedef int (*plane_pointer)[2][3];
typedef char *(*string_row_pointer)[3];
int row[2] = {3, 4};
int plane[2][3] = {{1, 2, 3}, {4, 5, 6}};
char *strings[3] = {"ab", "cd", "ef"};
row_pointer global_row = &row;
int first(row_pointer p) { return (*p)[1] + p[0][0]; }
int main(void) {
    plane_pointer q = &plane;
    string_row_pointer r = &strings;
    return first(&row) != 7 || (*global_row)[1] != 4 || (*q)[1][2] != 6 ||
           r[0][1][1] != 'd' || sizeof(row_pointer) != sizeof(int *) ||
           sizeof(*global_row) != 2 * sizeof(int) ||
           sizeof(*q) != 6 * sizeof(int) || sizeof(*r) != 3 * sizeof(char *);
}
