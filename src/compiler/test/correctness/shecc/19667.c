// expect: 0
int aggregate_address_rows[2][2][2][2] = {
    {{{2, 3}, {5, 7}}, {{11, 13}, {17, 19}}},
    {{{23, 29}, {31, 37}}, {{41, 43}, {47, 53}}}
};
int *aggregate_address_leaf[] = {
    &aggregate_address_rows[1][0][1][1]
};
int (*aggregate_address_plane[])[2][2] = {
    &aggregate_address_rows[0][1] + 1
};
int main(void) {
    if (*aggregate_address_leaf[0] != 37)
        return 1;
    return aggregate_address_plane[0][0][1][1] != 37;
}
