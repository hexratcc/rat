// expect: 1
struct global_compound_row_record { int value; };
struct global_compound_row_record (**global_compound_record_rows)[2] =
    (struct global_compound_row_record (*[])[2]){0, 0};
int main(void) {
    return global_compound_record_rows[0] == 0 &&
           global_compound_record_rows[1] == 0;
}
