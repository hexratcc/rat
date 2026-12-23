// expect: 0
int rows[2][2] = { { 1, 2 }, { 3, 4 } };
int planes[2][2][3] = { { { 1, 2, 3 }, { 4, 5, 6 } },
                        { { 7, 8, 9 }, { 10, 11, 12 } } };
int *row = rows[1];
int *after = rows[0] + 1;
int (*plane_row)[3] = planes[1] + 1;
int *slots[3] = { rows[1], rows[0] + 1, planes[1][1] + 2 };
int main(void) {
    static int *local = rows[1] + 1;
    return row[1] != 4 || *after != 2 || plane_row[0][0] != 10 ||
           *slots[0] != 3 || *slots[1] != 2 || *slots[2] != 12 || *local != 4;
}
