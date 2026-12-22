// expect: 30
static int file_table[2][2][2][2] =
    {{{{0, 1}, {2, 3}}, {{4, 5}, {6, 7}}},
      {{{8, 9}, {10, 11}}, {{12, 13}, {14, 15}}}};
int main(void) {
    int local_table[2][2][2][2] =
        {{{{15, 14}, {13, 12}}, {{11, 10}, {9, 8}}}};
    return file_table[1][0][1][1] + local_table[0][1][1][0] +
           local_table[1][0][0][0] + (sizeof(local_table) == 64 ? 10 : 0);
}
