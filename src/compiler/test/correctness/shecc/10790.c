// expect: 9
int main(void) { int rows[1][2]={{4,9}}; int (*p)[2]=rows; int i=0; (*p)[i++]++; return i+rows[0][0]+3; }
