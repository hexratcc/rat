// expect: 13
int main(void) { int rows[1][2]={{4,9}}; int (*p)[2]=rows; int old=(*p)[1]--; return old+rows[0][1]-4; }
