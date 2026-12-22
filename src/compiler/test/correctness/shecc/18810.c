// expect: 22
static int file_table[2][2][2][2] = {[1][1][0] = {4, 5}};
int main(void) {
    int local_table[2][2][2][2] = {[0][1][1] = {6, 7}};
    return file_table[1][1][0][0] + file_table[1][1][0][1] +
           local_table[0][1][1][0] + local_table[0][1][1][1];
}
