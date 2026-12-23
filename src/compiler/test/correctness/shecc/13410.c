// expect: 0
int global_address_plane_cube[2][2][2][2] = {
    {{{2, 3}, {5, 7}}, {{11, 13}, {17, 19}}},
    {{{23, 29}, {31, 37}}, {{41, 43}, {47, 53}}}
};
int (*global_address_plane)[2][2] =
    &global_address_plane_cube[0][1] + 1;
int main(void) {
    return global_address_plane != &global_address_plane_cube[1][0] ||
           global_address_plane[0][1][1] != 37;
}
