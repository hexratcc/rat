// expect: 0
int main(void) {
    int hyper[2][2][2][2] = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}},
                               {{{9, 10}, {11, 12}}, {{13, 14}, {15, 16}}}};
    typedef int (*hyper_pointer)[2][2][2][2];
    hyper_pointer p = &hyper;
    int i = 0, j = 0, k = 0, l = 0;
    int value = ((*p)[i++][j++][k++][l++] |= 8);
    return value != 9 || i != 1 || j != 1 || k != 1 || l != 1 ||
           (*p)[0][0][0][0] != 9;
}
