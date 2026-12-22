// expect: 15
typedef struct {
    int first;
    int second;
} container_t;

int main() {
    container_t c;
    c.first = 10;
    c.second = 5;
    return c.first + c.second;  /* 10 + 5 = 15 */
}
