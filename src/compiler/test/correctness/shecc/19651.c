// expect: 0
struct static_rank4_plane_box { int values[2][2][2][2]; };
int static_member_rank4_plane(void) {
    static struct static_rank4_plane_box box = {
        {{{{2, 3}, {5, 7}}, {{11, 13}, {17, 19}}},
         {{{23, 29}, {31, 37}}, {{41, 43}, {47, 53}}}}
    };
    static int (*plane)[2][2] = &box.values[0][1] + 1;
    return plane != &box.values[1][0] || plane[0][1][1] != 37;
}
int main(void) { return static_member_rank4_plane(); }
