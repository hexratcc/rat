// expect: 6
typedef struct { int x; int y; int z; } point_t;
int main() {
    point_t first = {1}, second = {2, 3};
    return first.x + first.y + first.z + second.x + second.y + second.z;
}
