// expect: 9
typedef int row[2];
row *rows(void) { static row value = {4, 5}; return &value; }
int main(void) { rows()[0][1] = 9; return rows()[0][1]; }
