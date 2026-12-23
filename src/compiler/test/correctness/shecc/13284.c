// expect: 0
typedef int global_compound_bounded_row[2];
global_compound_bounded_row *global_compound_bounded_typedef_rows =
    (global_compound_bounded_row[2]){ {5, 1}, {6, 7} };
int main(void) {
    return global_compound_bounded_typedef_rows[1][1] != 7 ||
           global_compound_bounded_typedef_rows[0][0] != 5;
}
