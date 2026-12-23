// expect: 10
int main(void) { int rows[1][2]={{4,9}}; int (*p)[2]=rows; int choice=1; (*p)[choice ? 1 : 0]++; return rows[0][1]; }
