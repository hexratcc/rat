// expect: 77
typedef struct {
    int x;
    int y;
} point_t;

typedef union {
    point_t pt;
    int values[2];
} point_union_t;

int main() {
    point_union_t u;
    u.pt.x = 30;
    u.pt.y = 47;
    return u.values[0] + u.values[1];  /* Returns 77 (30+47) */
}
