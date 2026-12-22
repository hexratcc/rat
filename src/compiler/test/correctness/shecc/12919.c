// expect: 0
int values[2][3] = {{2, 3, 5}, {7, 11, 13}};
int *pointers[1] = {&values[1][1]};
int main(void) { return *pointers[0] != 11; }
