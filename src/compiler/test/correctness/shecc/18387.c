// expect: 75
struct resumed { int items[3]; int b; int c; };
struct resumed global_resumed = {.items[1] = 5, .b = 6, 7};
int score(struct resumed *v) {
    return v->items[1] + v->b + v->c * 2 + v->items[2] * 3 + v->items[0] * 5;
}
int main(void) {
    struct resumed local_resumed = {.items[1] = 5, .b = 6, 7};
    static struct resumed static_resumed = {.items[1] = 5, .b = 6, 7};
    return score(&global_resumed) + score(&local_resumed) +
           score(&static_resumed);
}
