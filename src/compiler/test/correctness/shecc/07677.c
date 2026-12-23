// expect: 4
int main(void) {
    struct self { int x; };
    {
        struct self { struct self *p; int y; } s;
        s.p = &s;
        s.y = 4;
        return s.p->y;
    }
}
