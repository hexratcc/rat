// expect: 0
int global_plane[2][2][2][2] = { [1][1] = { {1, 2}, {3, 4} }, [0][1][1] = { 5, 6 } };
int main(void) {
    int local_plane[2][2][2][2] = { [1][1] = { {1, 2}, {3, 4} }, [0][1][1] = { 5, 6 } };
    static int static_plane[2][2][2][2] = { [1][1] = { {1, 2}, {3, 4} }, [0][1][1] = { 5, 6 } };
    return global_plane[1][1][1][0] + global_plane[1][1][1][1] +
           global_plane[0][1][1][1] + local_plane[1][1][1][0] +
           local_plane[1][1][1][1] + local_plane[0][1][1][1] +
           static_plane[1][1][1][0] + static_plane[1][1][1][1] +
           static_plane[0][1][1][1] != 39 || local_plane[1][1][0][1] != 2 ||
           local_plane[1][0][1][1] != 0;
}
