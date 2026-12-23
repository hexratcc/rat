// expect: 0
int main(void) {
    int hyper[2][2][2][2] = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}},
                               {{{9, 10}, {11, 12}}, {{13, 14}, {15, 16}}}};
    typedef int (*hyper_pointer)[2][2][2][2];
    hyper_pointer p = &hyper;
    int value = ((*p)[1][1][1][1] = 15);
    return value != 15 || (*p)[1][1][1][1] != 15;
}
