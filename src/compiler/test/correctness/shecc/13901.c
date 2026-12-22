// expect: 3
struct flexible_row { int count; int values[]; };
union flexible_holder { struct flexible_row row; int count; };
int main(void) {
    union { struct flexible_row row; char tag; } local;
    local.row.count = 3;
    return local.row.count + sizeof(union flexible_holder) - sizeof(int);
}
