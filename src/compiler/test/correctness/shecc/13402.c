// expect: 0
int global_address_cube[2][2][2][2] = {
    {{{2, 3}, {5, 7}}, {{11, 13}, {17, 19}}},
    {{{23, 29}, {31, 37}}, {{41, 43}, {47, 53}}}
};
int *global_address_cube_leaf = &global_address_cube[1][0][1][1];
int main(void) { return *global_address_cube_leaf != 37; }
