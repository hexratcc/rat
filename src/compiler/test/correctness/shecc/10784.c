// expect: 5
int main(void) { short rows[1][3]={{1,2,3}}; typedef short (*R)[3]; R p=rows; short old=(*p)[1]++; return old+rows[0][1]; }
