// expect: 12
struct psize_rows { int values[2][3]; };
static struct psize_rows psize_rows_object;
static int psize_member_row = sizeof((psize_rows_object.values)[1]);
int main(void) { return psize_member_row; }
