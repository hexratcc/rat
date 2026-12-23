// expect: 0
struct pair { int x, y; };
struct pair pairs[2] = {{1, 2}, {3, 4}};
struct pair *first(void) { return pairs; }
struct node;
typedef struct node *link;
struct node { int v; link next; };
struct node tail = {2, 0};
struct node head = {1, &tail};
struct node *list(void) { return &head; }
typedef struct pair duo[2];
duo *duos(void) { return &pairs; }
struct holder { int slots[3]; };
struct holder holder = {{1, 2, 3}};
struct holder *held(void) { return &holder; }
struct pair *(*callback)(void) = first;
int main(void)
{
    int value;

    first()->y = 8;
    first()->y += 1;
    (*first()).x = 5;
    if (pairs[0].y != 9 || pairs[0].x != 5)
        return 1;
    list()->next->v = 1;
    list()->next->v += 4;
    if (tail.v != 5)
        return 2;
    duos()[0][1].x = 7;
    held()->slots[1] = 9;
    callback()->x = 6;
    if (pairs[1].x != 7 || holder.slots[1] != 9 || pairs[0].x != 6)
        return 3;
    value = (first()->y = 12);
    first()->y++;
    ++first()->y;
    if (value != 12 || pairs[0].y != 14)
        return 4;
    return 0;
}
