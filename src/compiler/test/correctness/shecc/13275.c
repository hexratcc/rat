// expect: 0
typedef int global_compound_row[2];
global_compound_row *global_compound_typedef_rows =
    (global_compound_row[]){ {3, 8}, {4, 9} };
int main(void) {
    return global_compound_typedef_rows[1][0] != 4 ||
           global_compound_typedef_rows[0][1] != 8;
}
