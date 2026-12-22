// expect: 0
struct node;
typedef struct node *link;
struct node { int v; link next; };
typedef struct { char c; short s; } pair;
typedef pair *pair_ptr;
struct holder { char tag; pair_ptr p; const pair_ptr q; pair_ptr ps[2]; };
struct node n3 = {3, 0};
struct node n2 = {2, &n3};
struct node n1 = {1, &n2};
pair p0 = {10, 20};
pair p1 = {30, 40};
struct holder h = {'x', &p0, &p1, {&p0, &p1}};
struct node *head(void) { return &n1; }
struct holder *holder(void) { return &h; }
struct holder holder_value(void) { return h; }
int main(void)
{
    struct node *p = &n1;
    if (head()->next->v != 2 || head()->next->next->v != 3 || p->next->next->v != 3)
        return 1;
    if ((*head()->next).v != 2 || (*p).next->v != 2 || head()->next->next->next)
        return 2;
    if (holder()->p->s != 20 || holder_value().q->c != 30 || holder()->ps[1]->s != 40)
        return 3;
    ++head()->next->v;
    holder()->q->s++;
    if (n2.v != 3 || p1.s != 41 || sizeof(head()->next->v) != sizeof(int))
        return 4;
    return 0;
}
