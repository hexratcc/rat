// expect: 0
int values[2][3] = {{2, 3, 5}, {7, 11, 13}};
int (*next_row)[3] = &values[0] + 1;
int main(void) { return next_row[0][2] != 13; }
