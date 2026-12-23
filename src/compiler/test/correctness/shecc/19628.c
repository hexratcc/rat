// expect: 0
int static_rank4_leaf(void) {
    static int values[2][2][2][2] = {
        {{{2, 3}, {5, 7}}, {{11, 13}, {17, 19}}},
        {{{23, 29}, {31, 37}}, {{41, 43}, {47, 53}}}
    };
    static int *leaf = &values[1][0][1][1];
    return *leaf != 37;
}
int main(void) { return static_rank4_leaf(); }
