// expect: 33
static int file_table[2][2][2][2] = {[1][0][1][1] = 7, 8, 9};
int main(void) {
    int local_table[2][2][2][2] = {[0][1][0][1] = 4, 5};
    return file_table[1][0][1][1] + file_table[1][1][0][0] +
           file_table[1][1][0][1] + local_table[0][1][0][1] +
           local_table[0][1][1][0];
}
