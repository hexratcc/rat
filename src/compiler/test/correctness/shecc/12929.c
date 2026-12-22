// expect: 0
int values[2][3] = {{2, 3, 5}, {7, 11, 13}};
struct holder { int (*row)[3]; };
struct holder value = {&values[0] + 1};
int main(void) { return value.row[0][1] != 11; }
