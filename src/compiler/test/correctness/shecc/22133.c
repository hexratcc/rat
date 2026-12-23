// expect: 12
struct sizeof_grouped_row_inner { int values[2][3]; };
struct sizeof_grouped_row_holder { struct sizeof_grouped_row_inner *rows[2]; };
int main(void) {
    struct sizeof_grouped_row_holder value;
    return sizeof((value.rows[1])->values[1]);
}
