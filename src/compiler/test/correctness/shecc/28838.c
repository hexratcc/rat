// expect: 6
typedef int row[2];
row *rows(void) { static row value = {4, 5}; return &value; }
int main(void) { return ++(rows())[0][1]; }
