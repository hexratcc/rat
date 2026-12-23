// expect: 5
int main(void) {
    struct self { struct self *next; struct back { struct self *owner; } b; } s;
    s.b.owner = &s;
    return s.b.owner == &s ? 5 : 0;
}
